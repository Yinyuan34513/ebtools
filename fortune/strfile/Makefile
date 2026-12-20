# Standalone build for strfile(8) (FreeBSD base system tool).
#
# Invoked by the fortune/ Makefile, which supplies ALL_CFLAGS / ALL_LDFLAGS
# from the ebtools top-level Makefile.  The -I flag makes the compat
# sys/endian.h shim reachable.

PROG=	strfile

SRCS=	strfile.c

OBJS=	${SRCS:.c=.o}

COMPATDIR=	$(CURDIR)/../../compat

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -I$(COMPATDIR) -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean