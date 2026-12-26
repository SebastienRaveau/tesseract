#ifndef WRAPPERS_HCI_OPEN_DEV_H
# define WRAPPERS_HCI_OPEN_DEV_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/bluetooth.h>
# include <bluetooth/hci.h>
# include <bluetooth/hci_lib.h>

# ifdef WTRACE
#  define Ihci_open_dev(dev_id) _ihci_open_dev(dev_id, __FILE__, __LINE__)
# else
#  define Ihci_open_dev hci_open_dev
# endif
# define Whci_open_dev(dev_id) _whci_open_dev(dev_id, __FILE__, __LINE__)
# define Xhci_open_dev(dev_id) _xhci_open_dev(dev_id, __FILE__, __LINE__)
int _ihci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line);
int _whci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line);
int _xhci_open_dev(int dev_id, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
