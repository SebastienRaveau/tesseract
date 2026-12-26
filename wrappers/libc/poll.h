#ifndef WRAPPERS_POLL_H
# define WRAPPERS_POLL_H

# ifdef __cplusplus
extern "C" {
# endif

# include <poll.h>

# ifdef WTRACE
#  define Ipoll(fds, nfds, timeout) _ipoll(fds, nfds, timeout, __FILE__, __LINE__)
# else
#  define Ipoll poll
# endif
# define Wpoll(fds, nfds, timeout) _wpoll(fds, nfds, timeout, __FILE__, __LINE__)
# define Xpoll(fds, nfds, timeout) _xpoll(fds, nfds, timeout, __FILE__, __LINE__)
int _ipoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line);
int _wpoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line);
int _xpoll(struct pollfd *fds, unsigned long nfds, int timeout, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
