# Standalone build for rm (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C rm ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# rm.c reads/writes st_flags and calls lchflags(2)/fflagstostr(3); on
# non-FreeBSD systems the compat shims provide a zero-valued st_flags and
# no-op flag functions (see compat/freebsd_stubs.h), so the flag-handling
# code paths are inert.  Whiteouts (S_IFWHT/undelete(2)) are reported as
# "not found".  SIGINFO maps to SIGPOLL.

PROG=	rm

SRCS=	rm.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (chflags/undelete/statfs no-ops).  rm does
# not use ACLs, so the ACL section stays disabled (default).  Built as a
# separate object so it does not collide with mv's ACL-enabled build.
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_rm.o

# libbsd provides strmode/user_from_uid/group_from_gid/bsd_getopt.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

../compat/freebsd_stubs_rm.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_rm.o

.PHONY: all clean