#ifndef WRAPPERS_CHROOT_H
# define WRAPPERS_CHROOT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Ichroot(path) _ichroot(path, __FILE__, __LINE__)
# else
#  define Ichroot chroot
# endif
# define Wchroot(path) _wchroot(path, __FILE__, __LINE__)
# define Xchroot(path) _xchroot(path, __FILE__, __LINE__)
int _ichroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);
int _wchroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);
int _xchroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
