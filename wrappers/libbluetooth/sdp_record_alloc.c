#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_record_alloc.h"



sdp_record_t *_isdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_record_t *retval;

	printf("\033[36m%s:%d:sdp_record_alloc() == ", wrapper_caller_file, wrapper_caller_line);
	fflush(stdout);
	retval = sdp_record_alloc();
	printf("%p\033[39m\n", retval);
	return retval;
}



sdp_record_t *_wsdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_record_t *retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_record_alloc(wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_record_alloc();
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:sdp_record_alloc():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
	return retval;
}



sdp_record_t *_xsdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_record_t *retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_record_alloc(wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_record_alloc();
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:sdp_record_alloc():%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, strerror(errno));
		exit(-1);
	}
	return retval;
}
