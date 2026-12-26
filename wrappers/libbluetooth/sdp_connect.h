#ifndef WRAPPERS_SDP_CONNECT_H
# define WRAPPERS_SDP_CONNECT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_connect(src, dst, flags) _isdp_connect(src, dst, flags, __FILE__, __LINE__)
# else
#  define Isdp_connect sdp_connect
# endif
# define Wsdp_connect(src, dst, flags) _wsdp_connect(src, dst, flags, __FILE__, __LINE__)
# define Xsdp_connect(src, dst, flags) _xsdp_connect(src, dst, flags, __FILE__, __LINE__)
sdp_session_t *_isdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line);
sdp_session_t *_wsdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line);
sdp_session_t *_xsdp_connect(const bdaddr_t *src, const bdaddr_t *dst, uint32_t flags, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
