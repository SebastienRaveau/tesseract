#ifndef WRAPPERS_ACCEPT_H
# define WRAPPERS_ACCEPT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Iaccept(sockfd, address, address_len) _iaccept(sockfd, address, address_len, __FILE__, __LINE__)
# else
#  define Iaccept accept
# endif
# define Waccept(sockfd, address, address_len) _waccept(sockfd, address, address_len, __FILE__, __LINE__)
# define Xaccept(sockfd, address, address_len) _xaccept(sockfd, address, address_len, __FILE__, __LINE__)
int _iaccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _waccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _xaccept(int sockfd, struct sockaddr *address, socklen_t *address_len, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
