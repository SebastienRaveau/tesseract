#ifndef WRAPPERS_LISTEN_H
# define WRAPPERS_LISTEN_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/socket.h>

# ifdef WTRACE
#  define Ilisten(sockfd, backlog) _ilisten(sockfd, backlog, __FILE__, __LINE__)
# else
#  define Ilisten listen
# endif
# define Wlisten(sockfd, backlog) _wlisten(sockfd, backlog, __FILE__, __LINE__)
# define Xlisten(sockfd, backlog) _xlisten(sockfd, backlog, __FILE__, __LINE__)
int _ilisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line);
int _wlisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line);
int _xlisten(int sockfd, int backlog, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
