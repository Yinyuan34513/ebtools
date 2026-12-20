# Standalone build for tee (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C tee ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_CASPER -DNO_UDOM" \
#          ALL_LDFLAGS="-lbsd"
#
# tee uses Capsicum/casper for capability-mode file access and a unix(4)
# socket fallback for EOPNOTSUPP opens.  Neither is available off FreeBSD,
# so the standalone build defines NO_CASPER (caph_*() calls compiled out)
# and NO_UDOM (the socket fallback returns the original EOPNOTSUPP).

PROG=	tee

SRCS=	tee.c

OBJS=	${SRCS:.c=.o}

# NO_CASPER/NO_UDOM disable the Capsicum and unix-domain socket paths.
ALL_CFLAGS+=	-DNO_CASPER -DNO_UDOM
# libbsd provides strlcpy(3)/strnlen(3) and the __dead2 cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean