# Standalone build for realpath (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C realpath ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"

PROG=	realpath

SRCS=	realpath.c

OBJS=	${SRCS:.c=.o}

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean