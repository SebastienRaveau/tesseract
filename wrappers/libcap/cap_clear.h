#ifndef WRAPPERS_CAP_CLEAR_H
# define WRAPPERS_CAP_CLEAR_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/capability.h>

# ifdef WTRACE
#  define Icap_clear(cap_p) _icap_clear(cap_p, __FILE__, __LINE__)
# else
#  define Icap_clear cap_clear
# endif
# define Wcap_clear(cap_p) _wcap_clear(cap_p, __FILE__, __LINE__)
# define Xcap_clear(cap_p) _xcap_clear(cap_p, __FILE__, __LINE__)
int _icap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _wcap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _xcap_clear(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
