SRC		= child.c crc32.c main.c util.c \
wrappers/libbluetooth/hci_get_route.c \
wrappers/libbluetooth/hci_inquiry.c \
wrappers/libbluetooth/hci_open_dev.c \
wrappers/libbluetooth/sdp_close.c \
wrappers/libbluetooth/sdp_connect.c \
wrappers/libbluetooth/sdp_list_append.c \
wrappers/libbluetooth/sdp_record_alloc.c \
wrappers/libbluetooth/sdp_record_register.c \
wrappers/libbluetooth/sdp_set_access_protos.c \
wrappers/libbluetooth/sdp_set_browse_groups.c \
wrappers/libc/accept.c \
wrappers/libc/bind.c \
wrappers/libc/chdir.c \
wrappers/libc/chroot.c \
wrappers/libc/close.c \
wrappers/libc/connect.c \
wrappers/libc/dup2.c \
wrappers/libc/fclose.c \
wrappers/libc/fopen.c \
wrappers/libc/fork.c \
wrappers/libc/getgrnam.c \
wrappers/libc/getpwnam.c \
wrappers/libc/getsockopt.c \
wrappers/libc/listen.c \
wrappers/libc/malloc.c \
wrappers/libc/open.c \
wrappers/libc/poll.c \
wrappers/libc/prctl.c \
wrappers/libc/read.c \
wrappers/libc/setgid.c \
wrappers/libc/setsid.c \
wrappers/libc/setsockopt.c \
wrappers/libc/setuid.c \
wrappers/libc/sigaction.c \
wrappers/libc/sigemptyset.c \
wrappers/libc/socket.c \
wrappers/libc/wait.c \
wrappers/libc/write.c \
wrappers/libcap/cap_clear.c \
wrappers/libcap/cap_free.c \
wrappers/libcap/cap_get_proc.c \
wrappers/libcap/cap_set_flag.c \
wrappers/libcap/cap_set_proc.c
OBJ		= $(SRC:.c=.o)
EXE		= tesseract
BLUEZ_CFLAGS	= $(shell pkg-config --cflags bluez)
BLUEZ_LDFLAGS	= $(shell pkg-config --libs bluez)
CAP_CFLAGS	= $(shell pkg-config --cflags libcap)
CAP_LDFLAGS	= $(shell pkg-config --libs libcap)
GLIB20_CFLAGS	= $(shell pkg-config --cflags glib-2.0)
GLIB20_LDFLAGS	= $(shell pkg-config --libs glib-2.0)
CFLAGS		= -W -Wall $(BLUEZ_CFLAGS) $(CAP_FLAGS) $(GLIB20_CFLAGS)
LDFLAGS		= $(BLUEZ_LDFLAGS) $(CAP_LDFLAGS) $(GLIB20_LDFLAGS)
.PHONY		= all clean distclean backup

all		: debug

debug		: CFLAGS += -Werror -ggdb3 -DWTRACE=1
debug		: $(EXE)

release		: CFLAGS += -O2 -DNDEBUG=1
release		: $(EXE)
	strip --strip-all $(EXE)

$(EXE)		: $(OBJ)
	gcc -o $(EXE) $(OBJ) $(LDFLAGS)

.c.o		:
	gcc -o $@ -c $< $(CFLAGS)

clean		:
	rm -f $(OBJ)

distclean	: clean
	rm -f $(EXE)

install		: $(EXE)
	install -m 0755 $(EXE) /usr/local/bin/
