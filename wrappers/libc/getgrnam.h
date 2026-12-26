#ifndef WRAPPERS_GETGRNAM_H
# define WRAPPERS_GETGRNAM_H

# ifdef __cplusplus
extern "C" {
# endif

# include <grp.h>

# ifdef WTRACE
#  define Igetgrnam(name) _igetgrnam(name, __FILE__, __LINE__)
# else
#  define Igetgrnam getgrnam
# endif
# define Wgetgrnam(name) _wgetgrnam(name, __FILE__, __LINE__)
# define Xgetgrnam(name) _xgetgrnam(name, __FILE__, __LINE__)
struct group *_igetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);
struct group *_wgetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);
struct group *_xgetgrnam(const char *name, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
