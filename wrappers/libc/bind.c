#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "bind.h"



int _ibind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:bind(%d, %p, %u) == ", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len);
	fflush(stdout);
	retval = bind(sockfd, address, address_len);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wbind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ibind(sockfd, address, address_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = bind(sockfd, address, address_len);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:bind(%d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len, strerror(errno));
	return retval;
}



int _xbind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ibind(sockfd, address, address_len, wrapper_caller_file, wrapper_caller_line);
#else
	retval = bind(sockfd, address, address_len);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:bind(%d, %p, %u):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, address, address_len, strerror(errno));
		exit(-1);
	}
	return retval;
}
