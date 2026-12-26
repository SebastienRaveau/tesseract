#ifndef WRAPPERS_SETSID_H
# define WRAPPERS_SETSID_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Isetsid() _isetsid(__FILE__, __LINE__)
# else
#  define Isetsid setsid
# endif
# define Wsetsid() _wsetsid(__FILE__, __LINE__)
# define Xsetsid() _xsetsid(__FILE__, __LINE__)
pid_t _isetsid(const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _wsetsid(const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _xsetsid(const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
