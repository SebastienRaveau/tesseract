#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "prctl.h"



int _iprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:prctl(%d, %lu, %lu, %lu, %lu) == ", wrapper_caller_file, wrapper_caller_line, option, arg2, arg3, arg4, arg5);
	fflush(stdout);
	retval = prctl(option, arg2, arg3, arg4, arg5);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iprctl(option, arg2, arg3, arg4, arg5, wrapper_caller_file, wrapper_caller_line);
#else
	retval = prctl(option, arg2, arg3, arg4, arg5);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:prctl(%d, %lu, %lu, %lu, %lu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, option, arg2, arg3, arg4, arg5, strerror(errno));
	return retval;
}



int _xprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iprctl(option, arg2, arg3, arg4, arg5, wrapper_caller_file, wrapper_caller_line);
#else
	retval = prctl(option, arg2, arg3, arg4, arg5);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:prctl(%d, %lu, %lu, %lu, %lu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, option, arg2, arg3, arg4, arg5, strerror(errno));
		exit(-1);
	}
	return retval;
}
