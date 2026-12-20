# Standalone build for tail (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C tail ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_CASPER" \
#          ALL_LDFLAGS="-lbsd"
#
# tail uses the casper fileargs layer for capability-mode file opens and
# kqueue(2) for -f/-F follow mode.  Neither is available off FreeBSD, so
# the standalone build defines NO_CASPER: file opens go through plain
# fopen(2) (via the extern.h macros) and the follow loop falls back to the
# USE_SLEEP polling path (set_events() forces action = USE_SLEEP).

PROG=	tail

SRCS=	forward.c misc.c read.c reverse.c tail.c

OBJS=	${SRCS:.c=.o}

# NO_CASPER disables the casper fileargs and kqueue paths.
ALL_CFLAGS+=	-DNO_CASPER
# libbsd provides humanize_number(3)/getbsize(3) and the __dead2 cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean