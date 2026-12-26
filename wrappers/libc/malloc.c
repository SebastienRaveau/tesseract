#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "malloc.h"



void *_imalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line)
{
	void *retval;

	printf("\033[36m%s:%d:malloc(%zu) == ", wrapper_caller_file, wrapper_caller_line, size);
	fflush(stdout);
	retval = malloc(size);
	printf("%p\033[39m\n", retval);
	return retval;
}



void *_wmalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line)
{
	void *retval;

	errno = 0;
#ifdef WTRACE
	retval = _imalloc(size, wrapper_caller_file, wrapper_caller_line);
#else
	retval = malloc(size);
#endif
	if (NULL == retval && 0 != size)
		fprintf(stderr, "\033[33m%s:%d:malloc(%zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, size, strerror(errno));
	return retval;
}



void *_xmalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line)
{
	void *retval;

	errno = 0;
#ifdef WTRACE
	retval = _imalloc(size, wrapper_caller_file, wrapper_caller_line);
#else
	retval = malloc(size);
#endif
	if (NULL == retval && 0 != size) {
		fprintf(stderr, "\033[31m%s:%d:malloc(%zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, size, strerror(errno));
		exit(-1);
	}
	return retval;
}
