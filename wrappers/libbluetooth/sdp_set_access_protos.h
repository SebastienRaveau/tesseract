#ifndef WRAPPERS_SDP_SET_ACCESS_PROTOS_H
# define WRAPPERS_SDP_SET_ACCESS_PROTOS_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_set_access_protos(rec, ap) _isdp_set_access_protos(rec, ap, __FILE__, __LINE__)
# else
#  define Isdp_set_access_protos sdp_set_access_protos
# endif
# define Wsdp_set_access_protos(rec, ap) _wsdp_set_access_protos(rec, ap, __FILE__, __LINE__)
# define Xsdp_set_access_protos(rec, ap) _xsdp_set_access_protos(rec, ap, __FILE__, __LINE__)
int _isdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsdp_set_access_protos(sdp_record_t *rec, const sdp_list_t *ap, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
