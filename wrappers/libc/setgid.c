#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "setgid.h"



int _isetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:setgid(%d) == ", wrapper_caller_file, wrapper_caller_line, gid);
	fflush(stdout);
	retval = setgid(gid);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wsetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetgid(gid, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setgid(gid);
#endif
	if ((-1 == retval) || (0 != retval))
		fprintf(stderr, "\033[33m%s:%d:setgid(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, gid, strerror(errno));
	return retval;
}



int _xsetgid(gid_t gid, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _isetgid(gid, wrapper_caller_file, wrapper_caller_line);
#else
	retval = setgid(gid);
#endif
	if ((-1 == retval) || (0 != retval)) {
		fprintf(stderr, "\033[31m%s:%d:setgid(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, gid, strerror(errno));
		exit(-1);
	}
	return retval;
}
