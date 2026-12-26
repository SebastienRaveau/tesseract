#ifndef WRAPPERS_MALLOC_H
# define WRAPPERS_MALLOC_H

# ifdef __cplusplus
extern "C" {
# endif

# include <stdlib.h>

# ifdef WTRACE
#  define Imalloc(size) _imalloc(size, __FILE__, __LINE__)
# else
#  define Imalloc malloc
# endif
# define Wmalloc(size) _wmalloc(size, __FILE__, __LINE__)
# define Xmalloc(size) _xmalloc(size, __FILE__, __LINE__)
void *_imalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line);
void *_wmalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line);
void *_xmalloc(size_t size, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
