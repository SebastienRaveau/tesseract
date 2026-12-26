#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "accept.h"



int _iaccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:accept(%d, %p, %p) == ", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len);
	fflush(stdout);
	retval = accept(sockfd, address, address_len);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _waccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iaccept(sockfd, address, address_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = accept(sockfd, address, address_len);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:accept(%d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len, strerror(errno));
	return retval;
}



int _xaccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iaccept(sockfd, address, address_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = accept(sockfd, address, address_len);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:accept(%d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len, strerror(errno));
		exit(-1);
	}
	return retval;
}
