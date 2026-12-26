#ifndef WRAPPERS_SDP_CLOSE_H
# define WRAPPERS_SDP_CLOSE_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_close(session) _isdp_close(session, __FILE__, __LINE__)
# else
#  define Isdp_close sdp_close
# endif
# define Wsdp_close(session) _wsdp_close(session, __FILE__, __LINE__)
# define Xsdp_close(session) _xsdp_close(session, __FILE__, __LINE__)
int _isdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsdp_close(sdp_session_t *session, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
