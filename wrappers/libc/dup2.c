#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "dup2.h"



int _idup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:dup2(%d, %d) == ", wrapper_caller_file, wrapper_caller_line, oldfd, newfd);
	fflush(stdout);
	retval = dup2(oldfd, newfd);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wdup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _idup2(oldfd, newfd, wrapper_caller_file, wrapper_caller_line);
#else
	retval = dup2(oldfd, newfd);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:dup2(%d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, oldfd, newfd, strerror(errno));
	return retval;
}



int _xdup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _idup2(oldfd, newfd, wrapper_caller_file, wrapper_caller_line);
#else
	retval = dup2(oldfd, newfd);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:dup2(%d, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, oldfd, newfd, strerror(errno));
		exit(-1);
	}
	return retval;
}
