#ifndef WRAPPERS_OPEN_H
# define WRAPPERS_OPEN_H

# ifdef __cplusplus
extern "C" {
# endif

# include <fcntl.h>
# include <sys/stat.h>

# ifdef WTRACE
#  define Iopen(pathname, flags, mode) _iopen(pathname, flags, mode, __FILE__, __LINE__)
# else
#  define Iopen open
# endif
# define Wopen(pathname, flags, mode) _wopen(pathname, flags, mode, __FILE__, __LINE__)
# define Xopen(pathname, flags, mode) _xopen(pathname, flags, mode, __FILE__, __LINE__)
int _iopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line);
int _wopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line);
int _xopen(const char *pathname, int flags, mode_t mode, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
