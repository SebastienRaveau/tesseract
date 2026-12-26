#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "fork.h"



pid_t _ifork(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	printf("\033[36m%s:%d:fork() == ", wrapper_caller_file, wrapper_caller_line);
	fflush(stdout);
	retval = fork();
	printf("%d\033[39m\n", retval);
	return retval;
}



pid_t _wfork(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifork(wrapper_caller_file, wrapper_caller_line);
#else
	retval = fork();
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:fork():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
	return retval;
}



pid_t _xfork(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifork(wrapper_caller_file, wrapper_caller_line);
#else
	retval = fork();
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:fork():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
		exit(-1);
	}
	return retval;
}
