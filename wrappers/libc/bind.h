#ifndef WRAPPERS_BIND_H
# define WRAPPERS_BIND_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Ibind(sockfd, address, address_len) _ibind(sockfd, address, address_len, __FILE__, __LINE__)
# else
#  define Ibind bind
# endif
# define Wbind(sockfd, address, address_len) _wbind(sockfd, address, address_len, __FILE__, __LINE__)
# define Xbind(sockfd, address, address_len) _xbind(sockfd, address, address_len, __FILE__, __LINE__)
int _ibind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _wbind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _xbind(int sockfd, const struct sockaddr *address, socklen_t address_len, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
