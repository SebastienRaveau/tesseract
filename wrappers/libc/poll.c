#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "poll.h"



int _ipoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:poll(%p, %lu, %d) == ", wrapper_caller_file, wrapper_caller_line, fds, nfds, timeout);
	fflush(stdout);
	retval = poll(fds, nfds, timeout);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wpoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ipoll(fds, nfds, timeout, wrapper_caller_file, wrapper_caller_line);
#else
	retval = poll(fds, nfds, timeout);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:poll(%p, %lu, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fds, nfds, timeout, strerror(errno));
	return retval;
}



int _xpoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ipoll(fds, nfds, timeout, wrapper_caller_file, wrapper_caller_line);
#else
	retval = poll(fds, nfds, timeout);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:poll(%p, %lu, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fds, nfds, timeout, strerror(errno));
		exit(-1);
	}
	return retval;
}
