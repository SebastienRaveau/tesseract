#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "connect.h"



int _iconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:connect(%d, %p, %u) == ", wrapper_caller_file, wrapper_caller_line, sockfd, addr, addrlen);
	fflush(stdout);
	retval = connect(sockfd, addr, addrlen);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iconnect(sockfd, addr, addrlen, wrapper_caller_file, wrapper_caller_line);
#else
	retval = connect(sockfd, addr, addrlen);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:connect(%d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, addr, addrlen, strerror(errno));
	return retval;
}



int _xconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iconnect(sockfd, addr, addrlen, wrapper_caller_file, wrapper_caller_line);
#else
	retval = connect(sockfd, addr, addrlen);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:connect(%d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, addr, addrlen, strerror(errno));
		exit(-1);
	}
	return retval;
}
