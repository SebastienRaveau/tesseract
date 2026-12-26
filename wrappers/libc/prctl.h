#ifndef WRAPPERS_PRCTL_H
# define WRAPPERS_PRCTL_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/prctl.h>

# ifdef WTRACE
#  define Iprctl(option, arg2, arg3, arg4, arg5) _iprctl(option, arg2, arg3, arg4, arg5, __FILE__, __LINE__)
# else
#  define Iprctl prctl
# endif
# define Wprctl(option, arg2, arg3, arg4, arg5) _wprctl(option, arg2, arg3, arg4, arg5, __FILE__, __LINE__)
# define Xprctl(option, arg2, arg3, arg4, arg5) _xprctl(option, arg2, arg3, arg4, arg5, __FILE__, __LINE__)
int _iprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line);
int _wprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line);
int _xprctl(int option, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
