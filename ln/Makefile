# Standalone build for ln (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C ln ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# ln is small and portable; getprogname(3)/errc(3) come from libbsd and
# linkat(2)/PATH_MAX are available on glibc.  Only the __dead2 attribute
# on usage() needs the compat shim.

PROG=	ln

SRCS=	ln.c

OBJS=	${SRCS:.c=.o}

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean