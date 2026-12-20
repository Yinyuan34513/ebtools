# Standalone build for mv (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C mv ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd -lacl"
#
# mv.c preserves POSIX.1e ACLs on cross-device copies via acl_get_fd_np(3)/
# acl_set_fd_np(3); on non-FreeBSD systems the compat shims map these onto
# libacl's acl_get_fd(3)/acl_set_fd(3) (NFS4 ACLs are unsupported).  Mount-
# point detection falls back to a portable /proc/self/mountinfo check.
# File flags (st_flags/fchflags(2)) are inert via the compat shims.

PROG=	mv

SRCS=	mv.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (chflags/statfs/ACL mappings).  Built as a
# separate object with the ACL section enabled so it does not collide with
# rm's ACL-disabled build.
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_mv.o

# mv preserves POSIX.1e ACLs on cross-device copies; enable the ACL shim
# and link libacl (present on Linux; harmless no-op elsewhere).
ALL_CFLAGS+=	-DSTANDALONE_WITH_ACL
ALL_LDFLAGS+=	-lacl
# libbsd provides strmode/user_from_uid/group_from_gid/bsd_getopt.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

../compat/freebsd_stubs_mv.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_mv.o

.PHONY: all clean