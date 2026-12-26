#ifndef WRAPPERS_SDP_LIST_APPEND_H
# define WRAPPERS_SDP_LIST_APPEND_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_list_append(p, d) _isdp_list_append(p, d, __FILE__, __LINE__)
# else
#  define Isdp_list_append sdp_list_append
# endif
# define Wsdp_list_append(p, d) _wsdp_list_append(p, d, __FILE__, __LINE__)
# define Xsdp_list_append(p, d) _xsdp_list_append(p, d, __FILE__, __LINE__)
sdp_list_t *_isdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line);
sdp_list_t *_wsdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line);
sdp_list_t *_xsdp_list_append(sdp_list_t *p, void *d, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
