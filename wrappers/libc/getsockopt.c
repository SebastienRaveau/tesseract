#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "getsockopt.h"



int _igetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:getsockopt(%d, %d, %d, %p, %p) == ", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len);
	fflush(stdout);
	retval = getsockopt(sockfd, level, option_name, option_value, option_len);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wgetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetsockopt(sockfd, level, option_name, option_value, option_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getsockopt(sockfd, level, option_name, option_value, option_len);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:getsockopt(%d, %d, %d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len, strerror(errno));
	return retval;
}



int _xgetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _igetsockopt(sockfd, level, option_name, option_value, option_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = getsockopt(sockfd, level, option_name, option_value, option_len);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:getsockopt(%d, %d, %d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, level, option_name, option_value, option_len, strerror(errno));
		exit(-1);
	}
	return retval;
}
