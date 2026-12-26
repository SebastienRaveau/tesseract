#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_record_register.h"



int _isdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sdp_record_register(%p, %p, %" PRIu8 ") == ", wrapper_caller_file, wrapper_caller_line, session, rec, flags);
	fflush(stdout);
	retval = sdp_record_register(session, rec, flags);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_record_register(session, rec, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_record_register(session, rec, flags);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:sdp_record_register(%p, %p, %" PRIu8 "):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, session, rec, flags, strerror(errno));
	return retval;
}



int _xsdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_record_register(session, rec, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_record_register(session, rec, flags);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:sdp_record_register(%p, %p, %" PRIu8 "):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, session, rec, flags, strerror(errno));
		exit(-1);
	}
	return retval;
}
