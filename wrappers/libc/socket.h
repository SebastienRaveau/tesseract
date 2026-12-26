#ifndef WRAPPERS_SOCKET_H
# define WRAPPERS_SOCKET_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Isocket(domain, type, protocol) _isocket(domain, type, protocol, __FILE__, __LINE__)
# else
#  define Isocket socket
# endif
# define Wsocket(domain, type, protocol) _wsocket(domain, type, protocol, __FILE__, __LINE__)
# define Xsocket(domain, type, protocol) _xsocket(domain, type, protocol, __FILE__, __LINE__)
int _isocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsocket(int domain, int type, int protocol, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
