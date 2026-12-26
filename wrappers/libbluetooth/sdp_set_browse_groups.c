#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_set_browse_groups.h"



int _isdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sdp_set_browse_groups(%p, %p) == ", wrapper_caller_file, wrapper_caller_line, rec, seq);
	fflush(stdout);
	retval = sdp_set_browse_groups(rec, seq);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_set_browse_groups(rec, seq, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_set_browse_groups(rec, seq);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:sdp_set_browse_groups(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, rec, seq, strerror(errno));
	return retval;
}



int _xsdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_set_browse_groups(rec, seq, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_set_browse_groups(rec, seq);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:sdp_set_browse_groups(%p, %p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, rec, seq, strerror(errno));
		exit(-1);
	}
	return retval;
}
