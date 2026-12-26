#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "hci_get_route.h"



int _ihci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;
	char bdaddr_str[18];

	printf("\033[36m%s:%d:hci_get_route(%s) == ", wrapper_caller_file, wrapper_caller_line, NULL == bdaddr ? "(nil)" : ba2str(bdaddr,  bdaddr_str) ? bdaddr_str : "?");
	fflush(stdout);
	retval = hci_get_route(bdaddr);
	printf("%d\033[39m\n", retval);
	return retval;
}



int _whci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;
	char bdaddr_str[18];

	errno = 0;
#ifdef WTRACE
	retval = _ihci_get_route(bdaddr, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_get_route(bdaddr);
#endif
	if (0 > retval)
		fprintf(stderr, "\033[33m%s:%d:hci_get_route(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, NULL == bdaddr ? "(nil)" : ba2str(bdaddr,  bdaddr_str) ? bdaddr_str : "?", strerror(errno));
	return retval;
}



int _xhci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line)
{
	int retval;
	char bdaddr_str[18];

	errno = 0;
#ifdef WTRACE
	retval = _ihci_get_route(bdaddr, wrapper_caller_file, wrapper_caller_line);
#else
	retval = hci_get_route(bdaddr);
#endif
	if (0 > retval) {
		fprintf(stderr, "\033[31m%s:%d:hci_get_route(%s):%s\033[39m\n", wrapper_caller_file, wrapper_caller_line, NULL == bdaddr ? "(nil)" : ba2str(bdaddr,  bdaddr_str) ? bdaddr_str : "?", strerror(errno));
		exit(-1);
	}
	return retval;
}
