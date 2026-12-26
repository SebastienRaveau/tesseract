#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "chdir.h"



int _ichdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:chdir(%s) == ", wrapper_caller_file, wrapper_caller_line, path);
	fflush(stdout);
	retval = chdir(path);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wchdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ichdir(path, wrapper_caller_file, wrapper_caller_line);
#else
	retval = chdir(path);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:chdir(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, path, strerror(errno));
	return retval;
}



int _xchdir(const char *path, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ichdir(path, wrapper_caller_file, wrapper_caller_line);
#else
	retval = chdir(path);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:chdir(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, path, strerror(errno));
		exit(-1);
	}
	return retval;
}
