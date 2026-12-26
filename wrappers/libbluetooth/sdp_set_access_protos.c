#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_set_access_protos.h"



int _isdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sdp_set_access_protos(%p, %p) == ", wrapper_caller_file, wrapper_caller_line, rec, ap);
	fflush(stdout);
	retval = sdp_set_access_protos(rec, ap);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_set_access_protos(rec, ap, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_set_access_protos(rec, ap);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:sdp_set_access_protos(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, rec, ap, strerror(errno));
	return retval;
}



int _xsdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_set_access_protos(rec, ap, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_set_access_protos(rec, ap);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:sdp_set_access_protos(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, rec, ap, strerror(errno));
		exit(-1);
	}
	return retval;
}
