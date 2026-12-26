#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "setsockopt.h"



int _isetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:setsockopt(%d, %d, %d, %p, %u) == ", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len);
	fflush(stdout);
	retval = setsockopt(sockfd, level, option_name, option_value, option_len);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetsockopt(sockfd, level, option_name, option_value, option_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setsockopt(sockfd, level, option_name, option_value, option_len);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:setsockopt(%d, %d, %d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len, strerror(errno));
	return retval;
}



int _xsetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetsockopt(sockfd, level, option_name, option_value, option_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setsockopt(sockfd, level, option_name, option_value, option_len);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:setsockopt(%d, %d, %d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len, strerror(errno));
		exit(-1);
	}
	return retval;
}
