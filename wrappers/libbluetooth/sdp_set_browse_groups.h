#ifndef WRAPPERS_SDP_SET_BROWSE_GROUPS_H
# define WRAPPERS_SDP_SET_BROWSE_GROUPS_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_set_browse_groups(rec, seq) _isdp_set_browse_groups(rec, seq, __FILE__, __LINE__)
# else
#  define Isdp_set_browse_groups sdp_set_browse_groups
# endif
# define Wsdp_set_browse_groups(rec, seq) _wsdp_set_browse_groups(rec, seq, __FILE__, __LINE__)
# define Xsdp_set_browse_groups(rec, seq) _xsdp_set_browse_groups(rec, seq, __FILE__, __LINE__)
int _isdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsdp_set_browse_groups(sdp_record_t *rec, sdp_list_t *seq, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
