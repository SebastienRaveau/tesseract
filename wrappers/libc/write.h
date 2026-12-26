#ifndef WRAPPERS_WRITE_H
# define WRAPPERS_WRITE_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Iwrite(fd, buf, count) _iwrite(fd, buf, count, __FILE__, __LINE__)
# else
#  define Iwrite write
# endif
# define Wwrite(fd, buf, count) _wwrite(fd, buf, count, __FILE__, __LINE__)
# define Xwrite(fd, buf, count) _xwrite(fd, buf, count, __FILE__, __LINE__)
ssize_t _iwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line);
ssize_t _wwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line);
ssize_t _xwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
