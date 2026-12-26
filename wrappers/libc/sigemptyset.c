#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sigemptyset.h"



int _isigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sigemptyset(%p) == ", wrapper_caller_file, wrapper_caller_line, set);
	fflush(stdout);
	retval = sigemptyset(set);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isigemptyset(set, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sigemptyset(set);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:sigemptyset(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, set, strerror(errno));
	return retval;
}



int _xsigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isigemptyset(set, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sigemptyset(set);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:sigemptyset(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, set, strerror(errno));
		exit(-1);
	}
	return retval;
}
