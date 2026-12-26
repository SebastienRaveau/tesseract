#ifndef WRAPPERS_CONNECT_H
# define WRAPPERS_CONNECT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Iconnect(sockfd, addr, addrlen) _iconnect(sockfd, addr, addrlen, __FILE__, __LINE__)
# else
#  define Iconnect connect
# endif
# define Wconnect(sockfd, addr, addrlen) _wconnect(sockfd, addr, addrlen, __FILE__, __LINE__)
# define Xconnect(sockfd, addr, addrlen) _xconnect(sockfd, addr, addrlen, __FILE__, __LINE__)
int _iconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line);
int _wconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line);
int _xconnect(int sockfd, const struct sockaddr *addr, socklen_t addrlen, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
