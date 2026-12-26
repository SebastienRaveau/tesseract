#ifndef TESSERACT_UTIL_H
# define TESSERACT_UTIL_H

# include <sys/types.h>

int strict_Wmalloc(void **ptr, size_t size);
void strict_free(void **ptr);
int full_write(int fd, const void *buf, size_t *count);

#endif
