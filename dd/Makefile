# Standalone build for dd (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C dd ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_CASPER" \
#          ALL_LDFLAGS="-lbsd"
#
# dd uses Capsicum/casper for capability-mode file access and the
# FreeBSD-specific FIODTYPE ioctl to classify tape vs disk devices.  Neither
# is available off FreeBSD, so the standalone build defines NO_CASPER: file
# opens go through plain open(2) and getfdtype() falls back to a portable
# stat/lseek-based classification (tape detection is lost).  humanize_number(3)
# and errc(3) come from libbsd.

PROG=	dd

SRCS=	args.c conv.c conv_tab.c dd.c misc.c position.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (standalone_fdtype and friends).
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_dd.o

# NO_CASPER disables the Capsicum/casper and FIODTYPE paths.
ALL_CFLAGS+=	-DNO_CASPER

all: ${PROG}

../compat/freebsd_stubs_dd.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_dd.o

.PHONY: all clean