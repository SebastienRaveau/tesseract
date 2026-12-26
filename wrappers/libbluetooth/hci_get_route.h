#ifndef WRAPPERS_HCI_GET_ROUTE_H
# define WRAPPERS_HCI_GET_ROUTE_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/bluetooth.h>
# include <bluetooth/hci.h>
# include <bluetooth/hci_lib.h>

# ifdef WTRACE
#  define Ihci_get_route(bdaddr) _ihci_get_route(bdaddr, __FILE__, __LINE__)
# else
#  define Ihci_get_route hci_get_route
# endif
# define Whci_get_route(bdaddr) _whci_get_route(bdaddr, __FILE__, __LINE__)
# define Xhci_get_route(bdaddr) _xhci_get_route(bdaddr, __FILE__, __LINE__)
int _ihci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line);
int _whci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line);
int _xhci_get_route(bdaddr_t *bdaddr, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
