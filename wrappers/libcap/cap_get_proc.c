#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "cap_get_proc.h"



cap_t _icap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	cap_t retval;

	printf("\033[36m%s:%d:cap_get_proc() == ", wrapper_caller_file, wrapper_caller_line);
	fflush(stdout);
	retval = cap_get_proc();
	printf("%p\033[39m\n", retval);
	return retval;
}



cap_t _wcap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	cap_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_get_proc(wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_get_proc();
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:cap_get_proc():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
	return retval;
}



cap_t _xcap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	cap_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_get_proc(wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_get_proc();
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:cap_get_proc():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
		exit(-1);
	}
	return retval;
}
