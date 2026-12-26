#ifndef WRAPPERS_CAP_FREE_H
# define WRAPPERS_CAP_FREE_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/capability.h>

# ifdef WTRACE
#  define Icap_free(cap_p) _icap_free(cap_p, __FILE__, __LINE__)
# else
#  define Icap_free cap_free
# endif
# define Wcap_free(cap_p) _wcap_free(cap_p, __FILE__, __LINE__)
# define Xcap_free(cap_p) _xcap_free(cap_p, __FILE__, __LINE__)
int _icap_free(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _wcap_free(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);
int _xcap_free(cap_t cap_p, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
