#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "write.h"



ssize_t _iwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	printf("\033[36m%s:%d:write(%d, %p, %zu) == ", wrapper_caller_file, wrapper_caller_line, fd, buf, count);
	fflush(stdout);
	retval = write(fd, buf, count);
	printf("%zd\033[39m\n", retval);
	return retval;
}



ssize_t _wwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iwrite(fd, buf, count, wrapper_caller_file, wrapper_caller_line);
#else
	retval = write(fd, buf, count);
#endif
	if (-1 == retval)
		fprintf(stderr, "\033[33m%s:%d:write(%d, %p, %zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fd, buf, count, strerror(errno));
	return retval;
}



ssize_t _xwrite(int fd, const void *buf, size_t count, const char *wrapper_caller_file, int wrapper_caller_line)
{
	ssize_t retval;

	errno = 0;
#ifdef WTRACE
	retval = _iwrite(fd, buf, count, wrapper_caller_file, wrapper_caller_line);
#else
	retval = write(fd, buf, count);
#endif
	if (-1 == retval) {
		fprintf(stderr, "\033[31m%s:%d:write(%d, %p, %zu):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fd, buf, count, strerror(errno));
		exit(-1);
	}
	return retval;
}
