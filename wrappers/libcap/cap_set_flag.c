#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "cap_set_flag.h"



int _icap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:cap_set_flag(%p, %d, %d, %p, %d) == ", wrapper_caller_file, wrapper_caller_line, cap_p, flag, ncap, caps, value);
	fflush(stdout);
	retval = cap_set_flag(cap_p, flag, ncap, caps, value);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wcap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_set_flag(cap_p, flag, ncap, caps, value, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_set_flag(cap_p, flag, ncap, caps, value);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:cap_set_flag(%p, %d, %d, %p, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, flag, ncap, caps, value, strerror(errno));
	return retval;
}



int _xcap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_set_flag(cap_p, flag, ncap, caps, value, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_set_flag(cap_p, flag, ncap, caps, value);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:cap_set_flag(%p, %d, %d, %p, %d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, flag, ncap, caps, value, strerror(errno));
		exit(-1);
	}
	return retval;
}
