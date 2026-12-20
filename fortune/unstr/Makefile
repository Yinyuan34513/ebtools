# Standalone build for unstr(1) (FreeBSD base system tool).
#
# Invoked by the fortune/ Makefile, which supplies ALL_CFLAGS / ALL_LDFLAGS
# from the ebtools top-level Makefile.  The -I flags make the compat
# sys/endian.h shim and the sibling strfile/ headers reachable.

PROG=	unstr

SRCS=	unstr.c

OBJS=	${SRCS:.c=.o}

COMPATDIR=	$(CURDIR)/../../compat

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -I$(COMPATDIR) -I$(CURDIR)/../strfile -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean