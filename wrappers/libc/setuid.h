#ifndef WRAPPERS_SETUID_H
# define WRAPPERS_SETUID_H

# ifdef __cplusplus
extern "C" {
# endif

# include <unistd.h>

# ifdef WTRACE
#  define Isetuid(uid) _isetuid(uid, __FILE__, __LINE__)
# else
#  define Isetuid setuid
# endif
# define Wsetuid(uid) _wsetuid(uid, __FILE__, __LINE__)
# define Xsetuid(uid) _xsetuid(uid, __FILE__, __LINE__)
int _isetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsetuid(uid_t uid, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
