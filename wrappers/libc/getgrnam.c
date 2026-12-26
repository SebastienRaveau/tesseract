#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "getgrnam.h"



struct group *_igetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct group *retval;

	printf("\033[36m%s:%d:getgrnam(%s) == ", wrapper_caller_file, wrapper_caller_line, name);
	fflush(stdout);
	retval = getgrnam(name);
	printf("%p\033[39m\n", retval);
	return retval;
}



struct group *_wgetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct group *retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetgrnam(name, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getgrnam(name);
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:getgrnam(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, name, "Unknown group");
	return retval;
}



struct group *_xgetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line)
{
	struct group *retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetgrnam(name, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getgrnam(name);
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:getgrnam(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, name, "Unknown group");
		exit(-1);
	}
	return retval;
}
