#include <errno.h>
#include <assert.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/if.h>
#include <linux/if_arp.h>
#include <linux/if_tun.h>
#include "child.h"
#include "util.h"
#include "crc32.h"
#include "wrappers/libc/close.h"
#include "wrappers/libc/open.h"
#include "wrappers/libc/poll.h"
#include "wrappers/libc/read.h"
#include "wrappers/libc/socket.h"
#include "wrappers/libcap/cap_clear.h"
#include "wrappers/libcap/cap_free.h"
#include "wrappers/libcap/cap_get_proc.h"
#include "wrappers/libcap/cap_set_flag.h"
#include "wrappers/libcap/cap_set_proc.h"

#define SLIP_END 0300
#define SLIP_ESC 0333
#define SLIP_ESC_END 0334
#define SLIP_ESC_ESC 0335



uint16_t raw_frame_mtu = DEFAULT_RAW_FRAME_MTU;
uint16_t sleth_frame_mtu = SLETH_SIZE(DEFAULT_RAW_FRAME_MTU);
struct child_context *current_child_context = NULL;
struct raw_frame_envelope *packed_raw_frame = NULL;
uint8_t *sleth_frame = NULL;
static struct pollfd child_poll[2] = { { .fd = -1 }, { .fd = -1 } };
bdaddr_t local_address;
static char if_name[IFNAMSIZ];



void child_atexit_callback(void)
{
	if (NULL != current_child_context)
		strict_free((void **)&current_child_context);
	if (NULL != packed_raw_frame)
		strict_free((void **)&packed_raw_frame);
	if (NULL != sleth_frame)
		strict_free((void **)&sleth_frame);
	if (-1 != child_poll[0].fd) {
		Wclose(child_poll[0].fd);
		child_poll[0].fd = -1;
	}
	if (-1 != child_poll[1].fd) {
		Wclose(child_poll[1].fd);
		child_poll[1].fd = -1;
	}
}



static int create_tap(void)
{
	int fd;
	struct ifreq ifr;
	cap_t caps;
	cap_value_t cap_list[1];
	int sockfd;

	if (NULL != (caps = Wcap_get_proc())) {
		cap_list[0] = CAP_NET_ADMIN;
		if (-1 != Wcap_set_flag(caps, CAP_EFFECTIVE, 1, cap_list, CAP_SET))
			Wcap_set_proc(caps);
		Wcap_free(caps);
	}
	if (-1 != (fd = Wopen(/*FIXME: "/dev/net/tun" */ "/tun", O_RDWR, 0))) {
		memset(&ifr, 0, sizeof(ifr));
		ifr.ifr_flags = IFF_TAP | IFF_NO_PI;
		ifr.ifr_name[0] = '\0';
		if (-1 == ioctl(fd, TUNSETIFF, (void *)&ifr)) {
			fprintf(stderr, "ioctl(%d, TUNSETIFF, %p):%s\n", fd, &ifr, strerror(errno));
			Wclose(fd);
			fd = -1;
		}
		memcpy(if_name, ifr.ifr_name, sizeof if_name);
		if (-1 != (sockfd = Wsocket(AF_INET, SOCK_DGRAM, 0))) {
			if (0 != memcmp(&local_address, BDADDR_ANY, sizeof local_address)) {
				memset(&ifr, 0, sizeof(ifr));
				memcpy(ifr.ifr_name, if_name, sizeof if_name);
				ifr.ifr_hwaddr.sa_family = ARPHRD_ETHER;
				ifr.ifr_hwaddr.sa_data[0] = ((const uint8_t *)&local_address)[5];
				ifr.ifr_hwaddr.sa_data[1] = ((const uint8_t *)&local_address)[4];
				ifr.ifr_hwaddr.sa_data[2] = ((const uint8_t *)&local_address)[3];
				ifr.ifr_hwaddr.sa_data[3] = ((const uint8_t *)&local_address)[2];
				ifr.ifr_hwaddr.sa_data[4] = ((const uint8_t *)&local_address)[1];
				ifr.ifr_hwaddr.sa_data[5] = ((const uint8_t *)&local_address)[0];
				if (-1 == ioctl(sockfd, SIOCSIFHWADDR, (void *)&ifr))
					fprintf(stderr, "ioctl(%s, SIOCSIFHWADDR):%s\n", if_name, strerror(errno));
			}
			memset(&ifr, 0, sizeof(ifr));
			memcpy(ifr.ifr_name, if_name, sizeof if_name);
			ifr.ifr_mtu = raw_frame_mtu;
			if (-1 == ioctl(sockfd, SIOCSIFMTU, (void *)&ifr))
				fprintf(stderr, "ioctl(%s, SIOCSIFMTU, %u):%s\n", if_name, raw_frame_mtu, strerror(errno));
			Wclose(sockfd);
		}
	}
	if (NULL != (caps = Wcap_get_proc())) {
		Wcap_clear(caps);
		Wcap_free(caps);
	}
	return fd;
}



int child_main(void)
{
	ssize_t len;
	uint8_t *packed_raw_cursor;
	uint8_t *sleth_cursor;
	int32_t sleth_accumulated = 0;
	uint16_t frame_start;
	uint16_t frame_end;
	uint8_t sleth_error;

	if_name[0] = '\0';
	if (!strict_Wmalloc((void **)&packed_raw_frame, sizeof (struct raw_frame_envelope) + raw_frame_mtu))
		return -1;
	if (!strict_Wmalloc((void **)&sleth_frame, sleth_frame_mtu)) {
		strict_free((void **)&packed_raw_frame);
		return -1;
	}
	child_poll[0].fd = current_child_context->sockfd;
	child_poll[0].events = POLLIN | POLLERR;
	child_poll[0].revents = 0;
	if (-1 == (child_poll[1].fd = create_tap()))
		return -1;
	child_poll[1].events = POLLIN | POLLERR;
	child_poll[1].revents = 0;
	while (-1 != Wpoll(child_poll, 2, -1) || EINTR == errno) {
		if (child_poll[0].revents & POLLIN) {
			assert(sleth_accumulated < sleth_frame_mtu);
			if (-1 == (len = Wread(child_poll[0].fd, sleth_frame + sleth_accumulated, sleth_frame_mtu - sleth_accumulated)))
				return -1;
			if (0 == len)
				return 0;
			assert(0 < len);
			sleth_accumulated += len;
			while (0 < sleth_accumulated) {
				for (frame_start = 0, frame_end = sleth_accumulated; frame_start < sleth_accumulated; ++frame_start)
					if (SLIP_END == sleth_frame[frame_start]) {
						for (; frame_start < sleth_accumulated; ++frame_start)
							if (SLIP_END != sleth_frame[frame_start])
								break;
						for (frame_end = frame_start; frame_end < sleth_accumulated; ++frame_end)
							if (SLIP_END == sleth_frame[frame_end])
								break;
						--frame_start;
						break;
					}
				if (frame_start >= sleth_accumulated) {
					sleth_accumulated = 0;
					break;
				}
				if (frame_end >= sleth_accumulated) {
					if (0 == frame_start && sleth_accumulated == sleth_frame_mtu) {
						sleth_accumulated = 0;
						break;
					}
					if (0 < frame_start && 0 < (sleth_accumulated -= frame_start))
						memmove(sleth_frame, sleth_frame + frame_start, sleth_accumulated);
					break;
				}
				if ((uint16_t)(frame_end + 1 - frame_start) >= SLETH_SIZE(1)) {
					sleth_cursor = &sleth_frame[frame_start + 1];
					packed_raw_cursor = (uint8_t *)packed_raw_frame;
					for (sleth_error = 0, len = frame_end - frame_start - 1; !sleth_error && 0 < len; --len, ++sleth_cursor)
						switch (*sleth_cursor) {
							case SLIP_END:
								assert(0);
								sleth_error = 1;
								break;
							case SLIP_ESC:
								if (--len < 1)
									sleth_error = 2;
								else
									switch (*++sleth_cursor) {
										case SLIP_ESC_END:
											*(packed_raw_cursor++) = SLIP_END;
											break;
										case SLIP_ESC_ESC:
											*(packed_raw_cursor++) = SLIP_ESC;
											break;
										default:
											sleth_error = 3;
								}
								break;
							default:
								*(packed_raw_cursor++) = *sleth_cursor;
						}
					len = packed_raw_cursor - (uint8_t *)packed_raw_frame;
					if (!sleth_error && btohs(packed_raw_frame->len) != len)
						sleth_error = 4;
					if (!sleth_error && packed_raw_frame->crc32 != htobl(crc32(0, 4 + (const uint8_t *)packed_raw_frame, len - 4)))
						sleth_error = 5;
					if (!sleth_error) {
						len -= sizeof (struct raw_frame_envelope);
						if (!full_write(child_poll[1].fd, packed_raw_frame->data, (size_t *)&len))
							return -1;
					} else
						fprintf(stderr, "SLEth error #%u\n", sleth_error);
				}
				if (0 < (sleth_accumulated -= frame_end + 1))
					memmove(sleth_frame, sleth_frame + frame_end + 1, sleth_accumulated);
				assert(0 <= sleth_accumulated);
			}
			child_poll[0].revents ^= POLLIN;
		}
		if (child_poll[1].revents & POLLIN) {
			if (-1 == (len = Wread(child_poll[1].fd, packed_raw_frame->data, raw_frame_mtu)))
				return -1;
			if (0 == len)
				return 0;
			assert(0 < len);
			if (0 < len) {
				len += sizeof (struct raw_frame_envelope);
				packed_raw_frame->len = htobs((uint16_t)len);
				packed_raw_frame->crc32 = htobl(crc32(0, 4 + (const uint8_t *)packed_raw_frame, len - 4));
				sleth_cursor = sleth_frame;
				*(sleth_cursor++) = SLIP_END;
				for (packed_raw_cursor = (uint8_t *)packed_raw_frame; 0 < len; --len, ++packed_raw_cursor) {
					switch (*packed_raw_cursor) {
						case SLIP_END:
							*(sleth_cursor++) = SLIP_ESC;
							*(sleth_cursor++) = SLIP_ESC_END;
							break;
						case SLIP_ESC:
							*(sleth_cursor++) = SLIP_ESC;
							*(sleth_cursor++) = SLIP_ESC_ESC;
							break;
						default:
							*(sleth_cursor++) = *packed_raw_cursor;
					}
				}
				*(sleth_cursor++) = SLIP_END;
				len = sleth_cursor - sleth_frame;
				// FIXME: slice per omtu
				if (!full_write(child_poll[0].fd, sleth_frame, (size_t *)&len))
					return -1;
			}
			child_poll[1].revents ^= POLLIN;
		}
		if (child_poll[0].revents & POLLERR || child_poll[1].revents & POLLERR)
			return -1;
	}
	return -1;
}
