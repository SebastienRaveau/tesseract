#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "hci_open_dev.h"



int _ihci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:hci_open_dev(%d) == ", wrapper_caller_file, wrapper_caller_line, dev_id);
	fflush(stdout);
	retval = hci_open_dev(dev_id);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _whci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ihci_open_dev(dev_id, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_open_dev(dev_id);
#endif
	if (0 > retval)
		fprintf(stderr, "\033[33m%s:%d:hci_open_dev(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, dev_id, strerror(errno));
	return retval;
}



int _xhci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ihci_open_dev(dev_id, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_open_dev(dev_id);
#endif
	if (0 > retval) {
		fprintf(stderr, "\033[31m%s:%d:hci_open_dev(%d):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, dev_id, strerror(errno));
		exit(-1);
	}
	return retval;
}
