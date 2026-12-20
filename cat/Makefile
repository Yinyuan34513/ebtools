# Standalone build for cat (FreeBSD base system tool).
#
# Built with NO_CASPER and NO_UDOM_SUPPORT: the base system's cat.c uses
# Capsicum/casper for capability-mode file access, which is not available
# off FreeBSD.  NO_CASPER routes file opens through plain open(2) while
# keeping the full cooked-output path (-n -s -b -e -E -t -v -A) and the
# copy_file_range fast path with a read/write fallback.  (BOOTSTRAP_CAT is
# deliberately NOT used: it trims cat down to -l/-u only.)
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C cat ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h -DNO_CASPER -DNO_UDOM_SUPPORT"

PROG=	cat

SRCS=	cat.c

OBJS=	${SRCS:.c=.o}

# These two are cat-specific; the rest comes from the top-level Makefile.
ALL_CFLAGS+=	-DNO_CASPER -DNO_UDOM_SUPPORT

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean