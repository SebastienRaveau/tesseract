#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "wait.h"



pid_t _iwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	printf("\033[36m%s:%d:wait(%p) == ", wrapper_caller_file, wrapper_caller_line, stat_loc);
	fflush(stdout);
	retval = wait(stat_loc);
	printf("%d\033[39m\n", retval);
	return retval;
}



pid_t _wwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iwait(stat_loc, wrapper_caller_file, wrapper_caller_line);
#else
	retval = wait(stat_loc);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:wait(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, stat_loc, strerror(errno));
	return retval;
}



pid_t _xwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iwait(stat_loc, wrapper_caller_file, wrapper_caller_line);
#else
	retval = wait(stat_loc);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:wait(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, stat_loc, strerror(errno));
		exit(-1);
	}
	return retval;
}
