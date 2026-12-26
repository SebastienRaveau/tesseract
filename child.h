#ifndef TESSERACT_CHILD_H
# define TESSERACT_CHILD_H

# include <stdint.h>
# include <sys/types.h>
# include <bluetooth/bluetooth.h>
# include <bluetooth/l2cap.h>

struct child_context
{
	int sockfd;
	struct sockaddr_l2 remote_address;
	socklen_t ra_len;
	pid_t pid;
};

struct raw_frame_envelope
{
	uint32_t crc32;
	uint16_t len;
	uint8_t data[0];
} __attribute__((packed));

# define SLETH_SIZE(raw_size) (1 + 2 * (sizeof (struct raw_frame_envelope) + raw_size) + 1)
# define MAX_RAW_FRAME_MTU ((0xFFFF - 1 - 1) / 2 - sizeof (struct raw_frame_envelope))
# define DEFAULT_RAW_FRAME_MTU 1560



int child_main(void);
void child_atexit_callback(void);

extern uint16_t raw_frame_mtu;
extern uint16_t sleth_frame_mtu;
extern struct child_context *current_child_context;
extern bdaddr_t local_address;

#endif
