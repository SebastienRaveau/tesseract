#ifndef WRAPPERS_SETGID_H
# define WRAPPERS_SETGID_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Isetgid(gid) _isetgid(gid, __FILE__, __LINE__)
# else
#  define Isetgid setgid
# endif
# define Wsetgid(gid) _wsetgid(gid, __FILE__, __LINE__)
# define Xsetgid(gid) _xsetgid(gid, __FILE__, __LINE__)
int _isetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
