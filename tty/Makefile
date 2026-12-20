# Standalone build for tty (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C tty ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# tty is small and portable; getprogname(3) comes from libbsd and the
# __dead2 attribute on usage() needs the compat shim.  No behavioural
# changes off FreeBSD.

PROG=	tty

SRCS=	tty.c

OBJS=	${SRCS:.c=.o}

# libbsd provides getprogname(3) and the __dead2 cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean