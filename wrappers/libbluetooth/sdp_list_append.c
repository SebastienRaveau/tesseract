#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_list_append.h"



sdp_list_t *_isdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_list_t *retval;

	printf("\033[36m%s:%d:sdp_list_append(%p, %p) == ", wrapper_caller_file, wrapper_caller_line, p, d);
	fflush(stdout);
	retval = sdp_list_append(p, d);
	printf("%p\033[39m\n", retval);
	return retval;
}



sdp_list_t *_wsdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_list_t *retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_list_append(p, d, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_list_append(p, d);
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:sdp_list_append(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, p, d, strerror(errno));
	return retval;
}



sdp_list_t *_xsdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_list_t *retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_list_append(p, d, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_list_append(p, d);
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:sdp_list_append(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, p, d, strerror(errno));
		exit(-1);
	}
	return retval;
}
