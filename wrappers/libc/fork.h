#ifndef WRAPPERS_FORK_H
# define WRAPPERS_FORK_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Ifork() _ifork(__FILE__, __LINE__)
# else
#  define Ifork fork
# endif
# define Wfork() _wfork(__FILE__, __LINE__)
# define Xfork() _xfork(__FILE__, __LINE__)
pid_t _ifork(const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _wfork(const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _xfork(const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
