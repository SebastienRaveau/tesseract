#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sigaction.h"



int _isigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sigaction(%d, %p, %p) == ", wrapper_caller_file, wrapper_caller_line, sig, act, oact);
	fflush(stdout);
	retval = sigaction(sig, act, oact);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isigaction(sig, act, oact, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sigaction(sig, act, oact);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:sigaction(%d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sig, act, oact, strerror(errno));
	return retval;
}



int _xsigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isigaction(sig, act, oact, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sigaction(sig, act, oact);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:sigaction(%d, %p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, sig, act, oact, strerror(errno));
		exit(-1);
	}
	return retval;
}
