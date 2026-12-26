#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "chroot.h"



int _ichroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:chroot(%s) == ", wrapper_caller_file, wrapper_caller_line, path);
	fflush(stdout);
	retval = chroot(path);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wchroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ichroot(path, wrapper_caller_file, wrapper_caller_line);
#else
	retval = chroot(path);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:chroot(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, path, strerror(errno));
	return retval;
}



int _xchroot(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ichroot(path, wrapper_caller_file, wrapper_caller_line);
#else
	retval = chroot(path);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:chroot(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, path, strerror(errno));
		exit(-1);
	}
	return retval;
}
