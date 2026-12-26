#ifndef WRAPPERS_GETSOCKOPT_H
# define WRAPPERS_GETSOCKOPT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Igetsockopt(sockfd, level, option_name, option_value, option_len) _igetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
# else
#  define Igetsockopt getsockopt
# endif
# define Wgetsockopt(sockfd, level, option_name, option_value, option_len) _wgetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
# define Xgetsockopt(sockfd, level, option_name, option_value, option_len) _xgetsockopt(sockfd, level, option_name, option_value, option_len, __FILE__, __LINE__)
int _igetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _wgetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line);
int _xgetsockopt(int sockfd, int level, int option_name, void *option_value, socklen_t *option_len, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
