# Standalone build for date (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C date ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# date uses nitems() (compat shim), clock_gettime/clock_settime/clock_getres
# and the utmpx interface (both available on glibc), plus getlogin() and
# __dead2 (compat shim).  No behavioural changes off FreeBSD.

PROG=	date

SRCS=	date.c vary.c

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