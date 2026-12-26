#ifndef WRAPPERS_SIGEMPTYSET_H
# define WRAPPERS_SIGEMPTYSET_H

# ifdef __cplusplus
extern "C" {
# endif

# include <signal.h>

# ifdef WTRACE
#  define Isigemptyset(set) _isigemptyset(set, __FILE__, __LINE__)
# else
#  define Isigemptyset sigemptyset
# endif
# define Wsigemptyset(set) _wsigemptyset(set, __FILE__, __LINE__)
# define Xsigemptyset(set) _xsigemptyset(set, __FILE__, __LINE__)
int _isigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line);
int _wsigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line);
int _xsigemptyset(sigset_t *set, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
