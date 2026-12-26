#ifndef WRAPPERS_CAP_SET_PROC_H
# define WRAPPERS_CAP_SET_PROC_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/capability.h>

# ifdef WTRACE
#  define Icap_set_proc(cap_p) _icap_set_proc(cap_p, __FILE__, __LINE__)
# else
#  define Icap_set_proc cap_set_proc
# endif
# define Wcap_set_proc(cap_p) _wcap_set_proc(cap_p, __FILE__, __LINE__)
# define Xcap_set_proc(cap_p) _xcap_set_proc(cap_p, __FILE__, __LINE__)
int _icap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _wcap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _xcap_set_proc(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
