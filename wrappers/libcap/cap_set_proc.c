#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "cap_set_proc.h"



int _icap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:cap_set_proc(%p) == ", wrapper_caller_file, wrapper_caller_line, cap_p);
	fflush(stdout);
	retval = cap_set_proc(cap_p);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wcap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_set_proc(cap_p, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_set_proc(cap_p);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:cap_set_proc(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, strerror(errno));
	return retval;
}



int _xcap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_set_proc(cap_p, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_set_proc(cap_p);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:cap_set_proc(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, strerror(errno));
		exit(-1);
	}
	return retval;
}
