#ifndef WRAPPERS_SDP_RECORD_ALLOC_H
# define WRAPPERS_SDP_RECORD_ALLOC_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/sdp.h>
# include <bluetooth/sdp_lib.h>

# ifdef WTRACE
#  define Isdp_record_alloc() _isdp_record_alloc(__FILE__, __LINE__)
# else
#  define Isdp_record_alloc sdp_record_alloc
# endif
# define Wsdp_record_alloc() _wsdp_record_alloc(__FILE__, __LINE__)
# define Xsdp_record_alloc() _xsdp_record_alloc(__FILE__, __LINE__)
sdp_record_t *_isdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line);
sdp_record_t *_wsdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line);
sdp_record_t *_xsdp_record_alloc(const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
