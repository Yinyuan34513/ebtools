# Standalone build for kill (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C kill ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# kill uses str2sig(3)/sig2str(3)/sys_signame[]/sys_nsig/SIG2STR_MAX, which
# the compat shims (added for timeout) provide portably over a signal-name
# table.  The bltin/bltin.h include is guarded by #ifdef SHELL and is not
# compiled for the standalone build.  No behavioural changes off FreeBSD.

PROG=	kill

SRCS=	kill.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (sys_signame/sys_nsig/str2sig/sig2str).
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_kill.o

# libbsd provides getprogname(3) and the __dead2 cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

../compat/freebsd_stubs_kill.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_kill.o

.PHONY: all clean