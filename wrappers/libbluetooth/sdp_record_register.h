#ifndef WRAPPERS_SDP_RECORD_REGISTER_H
# define WRAPPERS_SDP_RECORD_REGISTER_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_record_register(session, rec, flags) _isdp_record_register(session, rec, flags, __FILE__, __LINE__)
# else
#  define Isdp_record_register sdp_record_register
# endif
# define Wsdp_record_register(session, rec, flags) _wsdp_record_register(session, rec, flags, __FILE__, __LINE__)
# define Xsdp_record_register(session, rec, flags) _xsdp_record_register(session, rec, flags, __FILE__, __LINE__)
int _isdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsdp_record_register(sdp_session_t *session, sdp_record_t *rec, uint8_t flags, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
