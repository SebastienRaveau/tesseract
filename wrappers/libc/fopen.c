#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "fopen.h"



FILE *_ifopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	FILE *retval;

	printf("\033[36m%s:%d:fopen(%s, %s) == ", wrapper_caller_file, wrapper_caller_line, filename, mode);
	fflush(stdout);
	retval = fopen(filename, mode);
	printf("%p\033[39m\n", retval);
	return retval;
}



FILE *_wfopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	FILE *retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifopen(filename, mode, wrapper_caller_file, wrapper_caller_line);
#else
	retval = fopen(filename, mode);
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:fopen(%s, %s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, filename, mode, strerror(errno));
	return retval;
}



FILE *_xfopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line)
{
	FILE *retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifopen(filename, mode, wrapper_caller_file, wrapper_caller_line);
#else
	retval = fopen(filename, mode);
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:fopen(%s, %s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, filename, mode, strerror(errno));
		exit(-1);
	}
	return retval;
}
