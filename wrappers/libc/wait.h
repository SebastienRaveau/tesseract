#ifndef WRAPPERS_WAIT_H
# define WRAPPERS_WAIT_H

# ifdef __cplusplus
extern "C" {
# endif

# include <sys/wait.h>

# ifdef WTRACE
#  define Iwait(stat_loc) _iwait(stat_loc, __FILE__, __LINE__)
# else
#  define Iwait wait
# endif
# define Wwait(stat_loc) _wwait(stat_loc, __FILE__, __LINE__)
# define Xwait(stat_loc) _xwait(stat_loc, __FILE__, __LINE__)
pid_t _iwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _wwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line);
pid_t _xwait(int *stat_loc, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
