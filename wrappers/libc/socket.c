#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "socket.h"



int _isocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:socket(%d, %d, %d) == ", wrapper_caller_file, wrapper_caller_line, domain, type, protocol);
	fflush(stdout);
	retval = socket(domain, type, protocol);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isocket(domain, type, protocol, wrapper_caller_file, wrapper_caller_line);
#else
	retval = socket(domain, type, protocol);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:socket(%d, %d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, domain, type, protocol, strerror(errno));
	return retval;
}



int _xsocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isocket(domain, type, protocol, wrapper_caller_file, wrapper_caller_line);
#else
	retval = socket(domain, type, protocol);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:socket(%d, %d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, domain, type, protocol, strerror(errno));
		exit(-1);
	}
	return retval;
}
