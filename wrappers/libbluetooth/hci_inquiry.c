#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "hci_inquiry.h"



int _ihci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	printf("\033[36m%s:%d:hci_inquiry(%d, %d, %d, %p, %p, %ld) == ", wrapper_caller_file, wrapper_caller_line, dev_id, len, nrsp, lap, ii, flags);
	fflush(stdout);
	retval = hci_inquiry(dev_id, len, nrsp, lap, ii, flags);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _whci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ihci_inquiry(dev_id, len, nrsp, lap, ii, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_inquiry(dev_id, len, nrsp, lap, ii, flags);
#endif
	if (0 > retval)
		fprintf(stderr, "\033[33m%s:%d:hci_inquiry(%d, %d, %d, %p, %p, %ld):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, dev_id, len, nrsp, lap, ii, flags, strerror(errno));
	return retval;
}



int _xhci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;

	errno = 0;
#ifdef WTRACE
	retval = _ihci_inquiry(dev_id, len, nrsp, lap, ii, flags, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_inquiry(dev_id, len, nrsp, lap, ii, flags);
#endif
	if (0 > retval) {
		fprintf(stderr, "\033[31m%s:%d:hci_inquiry(%d, %d, %d, %p, %p, %ld):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, dev_id, len, nrsp, lap, ii, flags, strerror(errno));
		exit(-1);
	}
	return retval;
}
