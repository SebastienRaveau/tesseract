#ifndef WRAPPERS_SETSOCKOPT_H
# define WRAPPERS_SETSOCKOPT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Isetsockopt(sockfd, level, option_name, option_value, option_len) _isetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
# else
#  define Isetsockopt setsockopt
# endif
# define Wsetsockopt(sockfd, level, option_name, option_value, option_len) _wsetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
# define Xsetsockopt(sockfd, level, option_name, option_value, option_len) _xsetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
int _isetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsetsockopt(int sockfd, int level, int option_name, const void *option_value, socklen_t option_len, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
