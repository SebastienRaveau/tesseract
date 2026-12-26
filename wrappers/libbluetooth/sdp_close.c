#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_close.h"



int _isdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:sdp_close(%p) == ", wrapper_caller_file, wrapper_caller_line, session);
	fflush(stdout);
	retval = sdp_close(session);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_close(session, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_close(session);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:sdp_close(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, session, strerror(errno));
	return retval;
}



int _xsdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isdp_close(session, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_close(session);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:sdp_close(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, session, strerror(errno));
		exit(-1);
	}
	return retval;
}
