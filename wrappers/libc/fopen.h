#ifndef WRAPPERS_FOPEN_H
# define WRAPPERS_FOPEN_H

# ifdef __cplusplus
extern "C" {
# endif

# ifdef WTRACE
#  define Ifopen(filename, mode) _ifopen(filename, mode, __FILE__, __LINE__)
# else
#  define Ifopen fopen
# endif
# define Wfopen(filename, mode) _wfopen(filename, mode, __FILE__, __LINE__)
# define Xfopen(filename, mode) _xfopen(filename, mode, __FILE__, __LINE__)
FILE *_ifopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line);
FILE *_wfopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line);
FILE *_xfopen(const char *filename, const char *mode, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
