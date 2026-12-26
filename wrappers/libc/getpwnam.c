#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "getpwnam.h"



struct passwd *_igetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct passwd *retval;

	printf("\033[36m%s:%d:getpwnam(%s) == ", wrapper_caller_file, wrapper_caller_line, name);
	fflush(stdout);
	retval = getpwnam(name);
	printf("%p\033[39m\n", retval);
	return retval;
}



struct passwd *_wgetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct passwd *retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetpwnam(name, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getpwnam(name);
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:getpwnam(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, name, "Unknown user");
	return retval;
}



struct passwd *_xgetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct passwd *retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetpwnam(name, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getpwnam(name);
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:getpwnam(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, name, "Unknown user");
		exit(-1);
	}
	return retval;
}
