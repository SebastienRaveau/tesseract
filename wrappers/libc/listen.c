#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "listen.h"



int _ilisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:listen(%d, %d) == ", wrapper_caller_file, wrapper_caller_line, sockfd, backlog);
	fflush(stdout);
	retval = listen(sockfd, backlog);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wlisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ilisten(sockfd, backlog, wrapper_caller_file, wrapper_caller_line);
#else
	retval = listen(sockfd, backlog);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:listen(%d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, backlog, strerror(errno));
	return retval;
}



int _xlisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ilisten(sockfd, backlog, wrapper_caller_file, wrapper_caller_line);
#else
	retval = listen(sockfd, backlog);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:listen(%d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sockfd, backlog, strerror(errno));
		exit(-1);
	}
	return retval;
}
