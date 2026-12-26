#ifndef WRAPPERS_HCI_INQUIRY_H
# define WRAPPERS_HCI_INQUIRY_H

# ifdef __cplusplus
extern "C" {
# endif

# include <bluetooth/bluetooth.h>
# include <bluetooth/hci.h>
# include <bluetooth/hci_lib.h>

# ifdef WTRACE
#  define Ihci_inquiry(dev_id, len, nrsp, lap, ii, flags) _ihci_inquiry(dev_id, len, nrsp, lap, ii, flags, __FILE__, __LINE__)
# else
#  define Ihci_inquiry hci_inquiry
# endif
# define Whci_inquiry(dev_id, len, nrsp, lap, ii, flags) _whci_inquiry(dev_id, len, nrsp, lap, ii, flags, __FILE__, __LINE__)
# define Xhci_inquiry(dev_id, len, nrsp, lap, ii, flags) _xhci_inquiry(dev_id, len, nrsp, lap, ii, flags, __FILE__, __LINE__)
int _ihci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line);
int _whci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line);
int _xhci_inquiry(int dev_id, int len, int nrsp, const uint8_t *lap, inquiry_info **ii, long flags, const char *wrapper_caller_file, int wrapper_caller_line);

# ifdef __cplusplus
}
# endif

#endif
