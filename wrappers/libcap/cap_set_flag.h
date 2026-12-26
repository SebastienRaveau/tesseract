#ifndef WRAPPERS_CAP_SET_FLAG_H
# define WRAPPERS_CAP_SET_FLAG_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/capability.h>

# ifdef WTRACE
#  define Icap_set_flag(cap_p, flag, ncap, caps, value) _icap_set_flag(cap_p, flag, ncap, caps, value, __FILE__, __LINE__)
# else
#  define Icap_set_flag cap_set_flag
# endif
# define Wcap_set_flag(cap_p, flag, ncap, caps, value) _wcap_set_flag(cap_p, flag, ncap, caps, value, __FILE__, __LINE__)
# define Xcap_set_flag(cap_p, flag, ncap, caps, value) _xcap_set_flag(cap_p, flag, ncap, caps, value, __FILE__, __LINE__)
int _icap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line);
int _wcap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line);
int _xcap_set_flag(cap_t cap_p, cap_flag_t flag, int ncap, const cap_value_t *caps, cap_flag_value_t value, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
