#ifndef WRAPPERS_GETPWNAM_H
# define WRAPPERS_GETPWNAM_H

# ifdef __cplusplus
extern "C" {
# endif

# include <pwd.h>

# ifdef WTRACE
#  define Igetpwnam(name) _igetpwnam(name, __FILE__, __LINE__)
# else
#  define Igetpwnam getpwnam
# endif
# define Wgetpwnam(name) _wgetpwnam(name, __FILE__, __LINE__)
# define Xgetpwnam(name) _xgetpwnam(name, __FILE__, __LINE__)
struct passwd *_igetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);
struct passwd *_wgetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);
struct passwd *_xgetpwnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
