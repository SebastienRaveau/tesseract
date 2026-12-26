#ifndef WRAPPERS_READ_H
# define WRAPPERS_READ_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Iread(sockfd, buffer, length) _iread(sockfd, buffer, length, __FILE__, __LINE__)
# else
#  define Iread read
# endif
# define Wread(sockfd, buffer, length) _wread(sockfd, buffer, length, __FILE__, __LINE__)
# define Xread(sockfd, buffer, length) _xread(sockfd, buffer, length, __FILE__, __LINE__)
ssize_t _iread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line);
ssize_t _wread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line);
ssize_t _xread(int sockfd, void *buffer, size_t length, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
