#ifndef WRAPPERS_DUP2_H
# define WRAPPERS_DUP2_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Idup2(oldfd, newfd) _idup2(oldfd, newfd, __FILE__, __LINE__)
# else
#  define Idup2 dup2
# endif
# define Wdup2(oldfd, newfd) _wdup2(oldfd, newfd, __FILE__, __LINE__)
# define Xdup2(oldfd, newfd) _xdup2(oldfd, newfd, __FILE__, __LINE__)
int _idup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line);
int _wdup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line);
int _xdup2(int oldfd, int newfd, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
