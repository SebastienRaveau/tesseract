#ifndef WRAPPERS_SIGACTION_H
# define WRAPPERS_SIGACTION_H

# ifdef __cplusplus
extern "C" {
# endif

# include <signal.h>

# ifdef WTRACE
#  define Isigaction(sig, act, oact) _isigaction(sig, act, oact, __FILE__, __LINE__)
# else
#  define Isigaction sigaction
# endif
# define Wsigaction(sig, act, oact) _wsigaction(sig, act, oact, __FILE__, __LINE__)
# define Xsigaction(sig, act, oact) _xsigaction(sig, act, oact, __FILE__, __LINE__)
int _isigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsigaction(int sig, const struct sigaction *act, struct sigaction *oact, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
