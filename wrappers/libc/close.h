#ifndef WRAPPERS_CLOSE_H
# define WRAPPERS_CLOSE_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Iclose(fd) _iclose(fd, __FILE__, __LINE__)
# else
#  define Iclose close
# endif
# define Wclose(fd) _wclose(fd, __FILE__, __LINE__)
# define Xclose(fd) _xclose(fd, __FILE__, __LINE__)
int _iclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line);
int _wclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line);
int _xclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
