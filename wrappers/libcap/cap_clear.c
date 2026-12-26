#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "cap_clear.h"



int _icap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:cap_clear(%p) == ", wrapper_caller_file, wrapper_caller_line, cap_p);
	fflush(stdout);
	retval = cap_clear(cap_p);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wcap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_clear(cap_p, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_clear(cap_p);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:cap_clear(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, strerror(errno));
	return retval;
}



int _xcap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _icap_clear(cap_p, wrapper_caller_file, wrapper_caller_line);
#else
	retval = cap_clear(cap_p);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:cap_clear(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, cap_p, strerror(errno));
		exit(-1);
	}
	return retval;
}
