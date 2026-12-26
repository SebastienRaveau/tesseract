#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "open.h"



int _iopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:open(%s, %d, 0%o) == ", wrapper_caller_file, wrapper_caller_line, pathname, flags, mode);
	fflush(stdout);
	retval = open(pathname, flags, mode);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iopen(pathname, flags, mode, wrapper_caller_file, wrapper_caller_line);
#else
	retval = open(pathname, flags, mode);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:open(%s, %d, 0%o):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, pathname, flags, mode, strerror(errno));
	return retval;
}



int _xopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iopen(pathname, flags, mode, wrapper_caller_file, wrapper_caller_line);
#else
	retval = open(pathname, flags, mode);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:open(%s, %d, 0%o):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, pathname, flags, mode, strerror(errno));
		exit(-1);
	}
	return retval;
}
