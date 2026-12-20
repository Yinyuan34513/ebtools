# Standalone build for false (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C false ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h"
#
# false is trivial (main returning 1); no FreeBSD-specific interfaces.

PROG=	false

SRCS=	false.c

OBJS=	${SRCS:.c=.o}

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean