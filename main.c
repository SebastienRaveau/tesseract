#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <grp.h>
#include <pwd.h>
#include <poll.h>
#include <time.h>
#include <assert.h>
#include <sys/ioctl.h>
#include <glib.h>
#include <bluetooth/bluetooth.h>
#include <bluetooth/l2cap.h>
#include <bluetooth/sdp.h>
#include <bluetooth/sdp_lib.h>
#include "util.h"
#include "child.h"
#include "wrappers/libbluetooth/hci_get_route.h"
#include "wrappers/libbluetooth/hci_inquiry.h"
#include "wrappers/libbluetooth/hci_open_dev.h"
#include "wrappers/libbluetooth/sdp_close.h"
#include "wrappers/libbluetooth/sdp_connect.h"
#include "wrappers/libbluetooth/sdp_list_append.h"
#include "wrappers/libbluetooth/sdp_record_alloc.h"
#include "wrappers/libbluetooth/sdp_record_register.h"
#include "wrappers/libbluetooth/sdp_set_access_protos.h"
#include "wrappers/libbluetooth/sdp_set_browse_groups.h"
#include "wrappers/libc/accept.h"
#include "wrappers/libc/bind.h"
#include "wrappers/libc/chdir.h"
#include "wrappers/libc/chroot.h"
#include "wrappers/libc/close.h"
#include "wrappers/libc/connect.h"
#include "wrappers/libc/dup2.h"
#include "wrappers/libc/fclose.h"
#include "wrappers/libc/fopen.h"
#include "wrappers/libc/fork.h"
#include "wrappers/libc/getgrnam.h"
#include "wrappers/libc/getpwnam.h"
#include "wrappers/libc/getsockopt.h"
#include "wrappers/libc/listen.h"
#include "wrappers/libc/open.h"
#include "wrappers/libc/prctl.h"
#include "wrappers/libc/read.h"
#include "wrappers/libc/setgid.h"
#include "wrappers/libc/setsid.h"
#include "wrappers/libc/setsockopt.h"
#include "wrappers/libc/setuid.h"
#include "wrappers/libc/sigaction.h"
#include "wrappers/libc/sigemptyset.h"
#include "wrappers/libc/socket.h"
#include "wrappers/libc/poll.h"
#include "wrappers/libc/wait.h"
#include "wrappers/libcap/cap_free.h"
#include "wrappers/libcap/cap_get_proc.h"
#include "wrappers/libcap/cap_set_flag.h"
#include "wrappers/libcap/cap_set_proc.h"



static const uint16_t tesseract_l2_port = 4305;
//static const uint32_t tesseract_uuid_array[4] = { 0x436a, 0xa0f5, 0xde82, 0xcfac };
static void (*current_atexit_callback)(void) = NULL;
int retransmission_timeout = 10;
static int discovery_period = 60;
static int devnull = -1;
static sdp_session_t *sdp_session = NULL;
static struct pollfd parent_poll[1] = { { .fd = -1 } };
static GList *children = NULL;



static void child_freer(gpointer data)
{
	assert(NULL != data);
	if (NULL != data && current_child_context != data)
		free(data);
}



static void parent_atexit_callback(void)
{
	if (-1 != devnull) {
		Wclose(devnull);
		devnull = -1;
	}
	if (NULL != sdp_session) {
		Wsdp_close(sdp_session);
		sdp_session = NULL;
	}
	if (-1 != parent_poll[0].fd) {
		Wclose(parent_poll[0].fd);
		parent_poll[0].fd = -1;
	}
	if (NULL != children) {
		g_list_free_full(children, &child_freer);
		children = NULL;
	}
}



static void atexit_callback(void)
{
	if (NULL != current_atexit_callback)
		current_atexit_callback();
}



static void signal_handler(int signum)
{
	pid_t child_pid;
	GList *cursor;

	switch (signum) {
		case SIGCHLD:
			child_pid = Wwait(NULL);
			for (cursor = children; NULL != cursor; cursor = cursor->next) {
				assert(NULL != cursor->data);
				if (NULL != cursor->data && child_pid == ((struct child_context *)cursor->data)->pid) {
					strict_free((void **)&cursor->data);
					children = g_list_delete_link(children, cursor);
					break;
				}
			}
			break;
		case SIGINT:
		case SIGTERM:
			exit(0);
	}
}



static void show_usage(FILE *output)
{
	fprintf(output, "Usage:\n\ttesseract [options] [aa:bb:cc:dd:ee:ff]\n");
	fprintf(output, "Options:\n");
	fprintf(output, "\t-c /var/run/tesseract/      Chroot to /var/run/tesseract/\n");
	fprintf(output, "\t-d			       Daemonize (run in the background)\n");
	fprintf(output, "\t-g tesseract		       Run with privileges of group tesseract\n");
	fprintf(output, "\t-h			       Display this help and exit\n");
	fprintf(output, "\t-m 1560		       Set the MTU to 1560 (default)\n");
	fprintf(output, "\t-p /tesseract.pid           Write PID to /tesseract.pid (use with -d and -c)\n");
	fprintf(output, "\t-r 10		       Set the retransmission timeout to 10 * 365us (default)\n");
	fprintf(output, "\t-u tesseract		       Run with privileges of user tesseract\n");
	fprintf(output, "\t-w 60		       Scan for Bluetooth peers every 60 seconds (default)\n");
}



static void prepare_for_interrupts(void)
{
	struct sigaction sa;

	current_atexit_callback = &parent_atexit_callback;
	atexit(&atexit_callback);
	parent_poll[0].fd = Xsocket(AF_BLUETOOTH, SOCK_SEQPACKET, BTPROTO_L2CAP);
	memset(&sa, 0, sizeof sa);
	sa.sa_handler = &signal_handler;
	/* FIXME: sigprocmask */
	if (-1 != Wsigemptyset(&sa.sa_mask)) {
		Wsigaction(SIGCHLD, &sa, NULL);
		Wsigaction(SIGINT, &sa, NULL);
		Wsigaction(SIGTERM, &sa, NULL);
	}
	
}



static void process_command_line(int argc, char **argv)
{
	int tmp;
	const char *chroot_path = NULL;
	uint8_t daemonize = 0;
	struct group *gr_entry = NULL;
	struct passwd *pw_entry = NULL;
	FILE *pid_file = NULL;
	cap_t caps;
	cap_value_t cap_list[1];
	
	while (-1 != (tmp = getopt(argc, argv, "c:dg:hm:p:r:s:u:w:"))) {
		switch (tmp) {
			case 'c':
				chroot_path = optarg;
				break;
			case 'd':
				daemonize = 1;
				break;
			case 'g':
				gr_entry = Wgetgrnam(optarg);
				break;
			case 'h':
				show_usage(stdout);
				exit(0);
			case 'm':
				if ((tmp = atoi(optarg)) < 1 || MAX_RAW_FRAME_MTU < (unsigned int)tmp) {
					fprintf(stderr, "Error: %d is not an acceptable MTU (%ld)\n", tmp, MAX_RAW_FRAME_MTU);
					exit(-1);
				}
				raw_frame_mtu = (uint16_t)tmp;
				sleth_frame_mtu = SLETH_SIZE(raw_frame_mtu);
				break;
			case 'p':
				pid_file = Wfopen(optarg, "w");
				break;
			case 'r':
				if ((retransmission_timeout = atoi(optarg)) < 0) {
					fprintf(stderr, "Error: %d is not an acceptable retransmission timeout\n", retransmission_timeout);
					exit(-1);
				}
				break;
			case 'u':
				pw_entry = Wgetpwnam(optarg);
				break;
			case 'w':
				if ((discovery_period = atoi(optarg)) <= 10) {
					fprintf(stderr, "Error: %d is not an acceptable discovery period\n", discovery_period);
					exit(-1);
				}
				break;
			default:
				show_usage(stderr);
				exit(-1);
		}

	}
	if (-1 != (devnull = Wopen("/dev/null", O_RDONLY, 0)))
		Wdup2(devnull, STDIN_FILENO);
#if 0
	// FIXME: open /dev/net/tun first
	if (NULL != chroot_path) {
		Wchroot(chroot_path);
		Wchdir("/");
	}
#else
	// FIXME: Revert to "/dev/net/tun" in create_tap()
	Wchroot("/dev/net/");
	Wchdir("/");
	(void)chroot_path;
#endif
	if (NULL != (caps = Wcap_get_proc())) {
		cap_list[0] = CAP_NET_ADMIN;
		if (-1 != Wcap_set_flag(caps, CAP_PERMITTED, 1, cap_list, CAP_SET)
		&& -1 != Wcap_set_proc(caps)
		&& -1 != Wprctl(PR_SET_KEEPCAPS, 1, 0, 0, 0)) {
			if (NULL != gr_entry)
				Wsetgid(gr_entry->gr_gid);
			if (NULL != pw_entry) {
				if (NULL == gr_entry)
					Wsetgid(pw_entry->pw_gid);
				Wsetuid(pw_entry->pw_uid);
			}
		}
		Wcap_free(caps);
	}
	if (daemonize) {
		if (-1 != (tmp = Wfork())) {
			if (0 != tmp)
				exit(0);
			Wsetsid();
			if (-1 != (tmp = Wfork())) {
				if (0 != tmp)
					exit(0);
				if (-1 != devnull)
					Wdup2(devnull, STDOUT_FILENO);
			}
		}
	}
	if (NULL != pid_file) {
		fprintf(pid_file, "%d\n", getpid());
		fclose(pid_file);
		pid_file = NULL;
	}	
}



#if 0
static void register_for_service_discovery(void)
{
	uuid_t tesseract_uuid;
	sdp_record_t *sdp_record;
	uuid_t root_uuid;
	sdp_list_t *root_list;
	uuid_t l2cap_uuid;
	sdp_list_t *l2cap_list;
	sdp_list_t *proto_list;
	sdp_list_t *access_proto_list;

	sdp_uuid128_create(&tesseract_uuid, &tesseract_uuid_array);
	sdp_uuid16_create(&root_uuid, PUBLIC_BROWSE_GROUP);
	sdp_uuid16_create(&l2cap_uuid, L2CAP_UUID);
	if (NULL == (sdp_record = Wsdp_record_alloc()))
		return;
	sdp_set_service_id(sdp_record, tesseract_uuid);
	sdp_set_info_attr(sdp_record, "Tesseract", "Bluetooth Network Encapsulation Protocol", "Asgard");
	if (NULL == (root_list = Wsdp_list_append(0, &root_uuid))
	|| -1 == Wsdp_set_browse_groups(sdp_record, root_list)
	|| NULL == (l2cap_list = Wsdp_list_append(0, &l2cap_uuid))
	|| NULL == (proto_list = Wsdp_list_append(0, l2cap_list))
	|| NULL == (access_proto_list = Wsdp_list_append(0, proto_list))
	|| 0 != Wsdp_set_access_protos(sdp_record, access_proto_list)
	|| NULL == (sdp_session = Wsdp_connect(BDADDR_ANY, BDADDR_LOCAL, SDP_RETRY_IF_BUSY))) {
		sdp_record_free(sdp_record);
		sdp_record = NULL;
		return;
	}
	if (-1 == Wsdp_record_register(sdp_session, sdp_record, 0)) {
		Wsdp_close(sdp_session);
		sdp_session = NULL;
		sdp_record_free(sdp_record);
		sdp_record = NULL;
		return;
	}
}
#endif



void configure_socket(int sockfd)
{
	struct l2cap_options l2_opt;
	socklen_t l2_optlen;
	int lm_flags;

	l2_optlen = sizeof l2_opt;
	if (-1 != Wgetsockopt(sockfd, SOL_L2CAP, L2CAP_OPTIONS, &l2_opt, &l2_optlen)) {
		//printf("imtu = %d\nomtu = %d\n", l2_opt.imtu, l2_opt.omtu);
		l2_opt.imtu = l2_opt.omtu = sleth_frame_mtu;
		l2_opt.flush_to = retransmission_timeout;
		Wsetsockopt(sockfd, SOL_L2CAP, L2CAP_OPTIONS, &l2_opt, l2_optlen);
	}
	lm_flags = L2CAP_LM_AUTH;
	Wsetsockopt(sockfd, SOL_L2CAP, L2CAP_LM, &lm_flags, sizeof lm_flags);
}



static void scan_for_peers(void)
{
	int hci_id;
	int hci_sockfd;
	inquiry_info *hci_info = NULL;
	int max_responses;
	int got_responses;
	int i;
	GList *cursor;
	struct child_context *ctx = NULL;
	struct hci_dev_info hdi;

	memcpy(&local_address, BDADDR_ANY, sizeof local_address);
	if (-1 == (hci_id = Whci_get_route(NULL)) || -1 == (hci_sockfd = Whci_open_dev(hci_id)))
		return;
	memset(&hdi, 0, sizeof hdi);
	hdi.dev_id = hci_id;
	// FIXME: move outside of this function to execute only once
	if (0 == ioctl(hci_sockfd, HCIGETDEVINFO, (void *)&hdi))
		memcpy(&local_address, &hdi.bdaddr, sizeof local_address);
	for (max_responses = 256; 0 < max_responses && !strict_Wmalloc((void **)&hci_info, max_responses * sizeof (inquiry_info)); max_responses /= 2)
		;
	if (NULL == hci_info)
		return;
	if (-1 == (got_responses = Whci_inquiry(hci_id, 8, max_responses, NULL, &hci_info, IREQ_CACHE_FLUSH))) {
		strict_free((void **)&hci_info);
		return;
	}
	for (i = 0; i < got_responses; ++i) {
		for (cursor = children; NULL != cursor; cursor = cursor->next) {
			assert(NULL != cursor->data);
			if (NULL != cursor->data && !memcmp(&(hci_info + i)->bdaddr, &((struct child_context *)cursor->data)->remote_address.l2_bdaddr, sizeof (bdaddr_t)))
				break;
		}
		if (NULL != cursor)
			continue;
		if (!strict_Wmalloc((void **)&ctx, sizeof (struct child_context)))
			continue;
		if (-1 == (ctx->sockfd = Wsocket(PF_BLUETOOTH, SOCK_SEQPACKET, BTPROTO_L2CAP))) {
			strict_free((void **)&ctx);
			continue;
		}
		configure_socket(ctx->sockfd);
		memset(&ctx->remote_address, 0, sizeof (struct sockaddr_l2));
		ctx->remote_address.l2_family = AF_BLUETOOTH;
		ctx->remote_address.l2_psm = htobs(tesseract_l2_port);
		memcpy(&ctx->remote_address.l2_bdaddr, &(hci_info + i)->bdaddr, sizeof (bdaddr_t));
		ctx->ra_len = sizeof (struct sockaddr_l2);
		if (-1 == Wconnect(ctx->sockfd, (const struct sockaddr *)&ctx->remote_address, ctx->ra_len) || -1 == (ctx->pid = Wfork())) {
			Wclose(ctx->sockfd);
			ctx->sockfd = -1;
			strict_free((void **)&ctx);
			continue;
		}
		if (0 != ctx->pid) {
			Wclose(ctx->sockfd);
			ctx->sockfd = -1;
			children = g_list_prepend(children, ctx);
			ctx = NULL;
		} else {
			current_child_context = ctx;
			parent_atexit_callback();
			current_atexit_callback = &child_atexit_callback;
			exit(child_main());
		}
	}
	strict_free((void **)&hci_info);
	Wclose(hci_sockfd);
	hci_sockfd = -1;
}



int main(int argc, char **argv)
{
	struct sockaddr_l2 bind_address;
	int poll_timeout = 0;
	time_t last_scan = 0;
	struct child_context *ctx = NULL;

	assert(SLETH_SIZE(MAX_RAW_FRAME_MTU) < 0xFFFF);
	parent_poll[0].fd = Xsocket(AF_BLUETOOTH, SOCK_SEQPACKET, BTPROTO_L2CAP);
	prepare_for_interrupts();
	process_command_line(argc, argv);
	//register_for_service_discovery();
	configure_socket(parent_poll[0].fd);
	memset(&bind_address, 0, sizeof bind_address);
	bind_address.l2_family = AF_BLUETOOTH;
	memcpy(&bind_address.l2_bdaddr, BDADDR_ANY, sizeof (bdaddr_t));
	bind_address.l2_psm = htobs(tesseract_l2_port);
	if (-1 != Wbind(parent_poll[0].fd, (const struct sockaddr *)&bind_address, sizeof bind_address))
		Wlisten(parent_poll[0].fd, 10);
	parent_poll[0].events = POLLIN | POLLERR;
	parent_poll[0].revents = 0;
	while (-1 != Wpoll(parent_poll, 1, poll_timeout * 1000) || EINTR == errno) {
		if (parent_poll[0].revents & POLLIN) {
			if (strict_Wmalloc((void **)&ctx, sizeof (struct child_context))) {
				ctx->ra_len = sizeof (struct sockaddr_l2);
				if (-1 == (ctx->sockfd = Waccept(parent_poll[0].fd, (struct sockaddr *)&ctx->remote_address, &ctx->ra_len)))
					strict_free((void **)&ctx);
				else {
					assert(sizeof (struct sockaddr_l2) <= ctx->ra_len);
					if (-1 == (ctx->pid = Wfork())) {
						Wclose(ctx->sockfd);
						ctx->sockfd = -1;
						strict_free((void **)&ctx);
					} else {
						if (0 != ctx->pid) {
							Wclose(ctx->sockfd);
							ctx->sockfd = -1;
							children = g_list_prepend(children, ctx);
							ctx = NULL;
						} else {
							configure_socket(ctx->sockfd);
							current_child_context = ctx;
							parent_atexit_callback();
							current_atexit_callback = &child_atexit_callback;
							return child_main();
						}
					}
				}
			}
			parent_poll[0].revents ^= POLLIN;
		}
		if (parent_poll[0].revents & POLLERR) {
			fprintf(stderr, "Warning: error event on descriptor %d\n", parent_poll[0].fd);
			parent_poll[0].revents ^= POLLERR;
		}
		if (difftime(time(NULL), last_scan) >= discovery_period) {
			scan_for_peers();
			last_scan = time(NULL);
		}
		poll_timeout = discovery_period - difftime(time(NULL), last_scan);
	}

	return 0;
}
