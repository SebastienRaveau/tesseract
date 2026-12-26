#ifndef WRAPPERS_FCLOSE_H
# define WRAPPERS_FCLOSE_H

# ifdef __cplusplus
extern "C" {
# endif

# ifdef WTRACE
#  define Ifclose(stream) _ifclose(stream, __FILE__, __LINE__)
# else
#  define Ifclose fclose
# endif
# define Wfclose(stream) _wfclose(stream, __FILE__, __LINE__)
# define Xfclose(stream) _xfclose(stream, __FILE__, __LINE__)
int _ifclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line);
int _wfclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line);
int _xfclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
