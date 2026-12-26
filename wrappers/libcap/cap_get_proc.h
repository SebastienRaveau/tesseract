#ifndef WRAPPERS_CAP_GET_PROC_H
# define WRAPPERS_CAP_GET_PROC_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/capability.h>

# ifdef WTRACE
#  define Icap_get_proc() _icap_get_proc(__FILE__, __LINE__)
# else
#  define Icap_get_proc cap_get_proc
# endif
# define Wcap_get_proc() _wcap_get_proc(__FILE__, __LINE__)
# define Xcap_get_proc() _xcap_get_proc(__FILE__, __LINE__)
cap_t _icap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line);
cap_t _wcap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line);
cap_t _xcap_get_proc(const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
