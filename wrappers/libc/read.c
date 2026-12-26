#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "read.h"



ssize_t _iread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	printf("\033[36m%s:%d:read(%d, %p, %zu) == ", wrapper_caller_file, wrapper_caller_line, sockfd, buffer, length);
	fflush(stdout);
	retval = read(sockfd, buffer, length);
	printf("%zd\033[39m\n", retval);
	return retval;
}



ssize_t _wread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iread(sockfd, buffer, length, wrapper_caller_file, wrapper_caller_line);
#else
	retval = read(sockfd, buffer, length);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:read(%d, %p, %zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, buffer, length, strerror(errno));
	return retval;
}



ssize_t _xread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iread(sockfd, buffer, length, wrapper_caller_file, wrapper_caller_line);
#else
	retval = read(sockfd, buffer, length);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:read(%d, %p, %zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, buffer, length, strerror(errno));
		exit(-1);
	}
	return retval;
}
