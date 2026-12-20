# Standalone build for echo (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C echo ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_CASPER" \
#          ALL_LDFLAGS="-lbsd"
#
# echo uses Capsicum/casper to limit stdio and enter capability mode;
# neither is available off FreeBSD, so the standalone build defines
# NO_CASPER (the capsicum_helpers.h include and caph_*() calls are
# compiled out).

PROG=	echo

SRCS=	echo.c

OBJS=	${SRCS:.c=.o}

# NO_CASPER disables the Capsicum/casper path.
ALL_CFLAGS+=	-DNO_CASPER

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean