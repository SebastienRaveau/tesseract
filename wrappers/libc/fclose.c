#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "fclose.h"



int _ifclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:fclose(%p) == ", wrapper_caller_file, wrapper_caller_line, stream);
	fflush(stdout);
	retval = fclose(stream);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _wfclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifclose(stream, wrapper_caller_file, wrapper_caller_line);
#else
	retval = fclose(stream);
#endif
	if (0 != retval)
		fprintf(stderr, "\033[33m%s:%d:fclose(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, stream, strerror(errno));
	return retval;
}



int _xfclose(FILE *stream, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ifclose(stream, wrapper_caller_file, wrapper_caller_line);
#else
	retval = fclose(stream);
#endif
	if (0 != retval) {
		fprintf(stderr, "\033[31m%s:%d:fclose(%p):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, stream, strerror(errno));
		exit(-1);
	}
	return retval;
}
