# Standalone build for timeout (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C timeout ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# timeout uses the FreeBSD-specific procctl(2) reaper interface to reap
# grandchildren and signal the whole descendant subtree, plus the FreeBSD
# libc extensions sys_signame[]/sys_nsig for signal names.  The compat
# shims provide a portable /proc-based reaper emulation and a signal-name
# table (see compat/freebsd_stubs.h).  Everything else (setitimer, waitid,
# pipe2, sigaction, fork/execvp) is standard POSIX and available on glibc.

PROG=	timeout

SRCS=	timeout.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (procctl reaper emulation, sys_signame).
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_timeout.o

# libbsd provides getprogname(3) and the __dead2/__printflike cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

../compat/freebsd_stubs_timeout.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_timeout.o

.PHONY: all clean