#ifndef WRAPPERS_CHDIR_H
# define WRAPPERS_CHDIR_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Ichdir(path) _ichdir(path, __FILE__, __LINE__)
# else
#  define Ichdir chdir
# endif
# define Wchdir(path) _wchdir(path, __FILE__, __LINE__)
# define Xchdir(path) _xchdir(path, __FILE__, __LINE__)
int _ichdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);
int _wchdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);
int _xchdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
