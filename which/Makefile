# Standalone build for which (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C which ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h"
#
# which is small and portable; no FreeBSD-specific interfaces.

PROG=	which

SRCS=	which.c

OBJS=	${SRCS:.c=.o}

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean