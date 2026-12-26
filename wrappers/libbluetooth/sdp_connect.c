#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "sdp_connect.h"



sdp_session_t *_isdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_session_t *retval;
	char src_str[18];
	char dst_str[18];

	printf("\033[36m%s:%d:sdp_connect(%s, %s, %" PRIu32 ") == ", wrapper_caller_file, wrapper_caller_line, NULL == src ? "(nil)" : ba2str(src,  src_str) ? src_str : "?", NULL == dst ? "(nil)" : ba2str(dst,  dst_str) ? dst_str : "?", flags);
	fflush(stdout);
	retval = sdp_connect(src, dst, flags);
	printf("%p\033[39m\n", retval);
	return retval;
}



sdp_session_t *_wsdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_session_t *retval;
	char src_str[18];
	char dst_str[18];

	errno = 0;
#ifdef WTRACE
	retval = _isdp_connect(src, dst, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_connect(src, dst, flags);
#endif
	if (NULL == retval)
		fprintf(stderr, "\033[33m%s:%d:sdp_connect(%s, %s, %" PRIu32 "):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, NULL == src ? "(nil)" : ba2str(src,  src_str) ? src_str : "?", NULL == dst ? "(nil)" : ba2str(dst,  dst_str) ? dst_str : "?", flags, strerror(errno));
	return retval;
}



sdp_session_t *_xsdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	sdp_session_t *retval;
	char src_str[18];
	char dst_str[18];

	errno = 0;
#ifdef WTRACE
	retval = _isdp_connect(src, dst, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = sdp_connect(src, dst, flags);
#endif
	if (NULL == retval) {
		fprintf(stderr, "\033[31m%s:%d:sdp_connect(%s, %s, %" PRIu32 "):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, NULL == src ? "(nil)" : ba2str(src,  src_str) ? src_str : "?", NULL == dst ? "(nil)" : ba2str(dst,  dst_str) ? dst_str : "?", flags, strerror(errno));
		exit(-1);
	}
	return retval;
}
