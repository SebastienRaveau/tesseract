#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "close.h"



int _iclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:close(%d) == ", wrapper_caller_file, wrapper_caller_line, fd);
	fflush(stdout);
	retval = close(fd);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iclose(fd, wrapper_caller_file, wrapper_caller_line);
#else
	retval = close(fd);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:close(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fd, strerror(errno));
	return retval;
}



int _xclose(int fd, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _iclose(fd, wrapper_caller_file, wrapper_caller_line);
#else
	retval = close(fd);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:close(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, fd, strerror(errno));
		exit(-1);
	}
	return retval;
}
