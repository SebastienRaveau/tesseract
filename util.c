#include "util.h"
#include <errno.h>
#include <assert.h>
#include "wrappers/libc/malloc.h"
#include "wrappers/libc/write.h"



int strict_Wmalloc(void **ptr, size_t size)
{
	assert(NULL != ptr);
	if (NULL == ptr) {
		errno = EINVAL;
		return 0;
	}
	assert(NULL == *ptr);
	assert(0 != size);
	return NULL != (*ptr = Wmalloc(size));
}



void strict_free(void **ptr)
{
	assert(NULL != ptr);
	if (NULL == ptr)
		return;
	assert(NULL != *ptr);
	free(*ptr);
	*ptr = NULL;
}



int full_write(int fd, const void *buf, size_t *count)
{
	size_t total_written = 0;
	ssize_t now_written;

	for (total_written = 0; total_written < *count; total_written += now_written) {
		if (-1 == (now_written = Wwrite(fd, buf + total_written, *count - total_written))) {
			*count = total_written;
			return 0;
		}
	}
	return 1;
}
