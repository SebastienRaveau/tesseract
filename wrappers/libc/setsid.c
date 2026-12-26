#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "setsid.h"



pid_t _isetsid(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	printf("\033[36m%s:%d:setsid() == ", wrapper_caller_file, wrapper_caller_line);
	fflush(stdout);
	retval = setsid();
	printf("%d\033[39m\n", retval);
	return retval;
}



pid_t _wsetsid(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetsid(wrapper_caller_file, wrapper_caller_line);
#else
	retval = setsid();
#endif
	if ((pid_t)-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:setsid():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
	return retval;
}



pid_t _xsetsid(const char *wrapper_caller_file, int wrapper_caller_line)
{
	pid_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetsid(wrapper_caller_file, wrapper_caller_line);
#else
	retval = setsid();
#endif
	if ((pid_t)-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:setsid():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
		exit(-1);
	}
	return retval;
}
