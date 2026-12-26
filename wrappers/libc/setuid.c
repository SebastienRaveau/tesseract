#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "setuid.h"



int _isetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:setuid(%d) == ", wrapper_caller_file, wrapper_caller_line, uid);
	fflush(stdout);
	retval = setuid(uid);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetuid(uid, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setuid(uid);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:setuid(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, uid, strerror(errno));
	return retval;
}



int _xsetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetuid(uid, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setuid(uid);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:setuid(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, uid, strerror(errno));
		exit(-1);
	}
	return retval;
}
