# Standalone build for ls (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C ls ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_MAC -DSTANDALONE_WITH_ACL" \
#          ALL_LDFLAGS="-lbsd -lncursesw -lintl"
#
# ls uses several FreeBSD-only interfaces:
#   - the MAC framework (sys/mac.h) for -Z labels; disabled via NO_MAC,
#     which prints "-" in place of the label (no MAC framework on Linux)
#   - fflagstostr(3)/st_flags for the -l flags column; the compat shim
#     returns an empty string so the column shows "-"
#   - acl_get_link_np(3)/acl_is_trivial_np(3) with _PC_ACL_* pathconf for
#     the ACL '+' indicator; mapped onto libacl (no ACL support detected
#     off FreeBSD, so aclmode() bails out early)
#   - termcap for --color (COLORLS); provided by ncursesw on Linux
#   - humanize_number(3)/strtonum(3)/getbsize(3)/getprogname(3) from libbsd
#   - S_IFWHT/S_ISWHT whiteout types and MAXPATHLEN/NODEV from the shim

PROG=	ls

SRCS=	cmp.c ls.c print.c util.c

OBJS=	${SRCS:.c=.o}

# The compat shim implementation (fflagstostr, ACL link no-ops, ...).
COMPAT_SRCS=	../compat/freebsd_stubs.c
COMPAT_OBJS=	../compat/freebsd_stubs_ls.o

# NO_MAC disables the MAC label path; STANDALONE_WITH_ACL enables the
# ACL shim (acl_get_link_np/acl_is_trivial_np mapped onto libacl);
# NO_BIRTHTIME falls back to mtime for -U sorting (glibc's struct stat has
# no st_birthtim; birth time requires statx(2)); NO_FFLAGS disables the
# st_flags/fflagstostr column (glibc's struct stat has no st_flags).
ALL_CFLAGS+=	-DNO_MAC -DSTANDALONE_WITH_ACL -DNO_BIRTHTIME -DNO_FFLAGS

# COLORLS enables --color via termcap; tinfo provides tgetent/tgetstr.
# libacl provides acl_free/acl_get_fd/acl_set_fd used by the ACL shim and
# aclmode().
ALL_CFLAGS+=	-DCOLORLS
ALL_LDFLAGS+=	-ltinfo -lacl

all: ${PROG}

../compat/freebsd_stubs_ls.o: ../compat/freebsd_stubs.c ../compat/freebsd_stubs.h
	${CC} ${ALL_CFLAGS} -c $< -o $@

${PROG}: ${OBJS} ${COMPAT_OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${COMPAT_OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS} ../compat/freebsd_stubs_ls.o

.PHONY: all clean