# Standalone build for grep (FreeBSD base system tool).
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C grep ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# grep uses warnc(3)/fgetln(3) (libbsd), getprogname(3) (libbsd), and
# clock_gettime(CLOCK_MONOTONIC) (glibc).  Its regex.h usage is portable:
# glibc lacks REG_NOSPEC/REG_LITERAL, so grep.h defines WITH_INTERNAL_NOSPEC
# and grep.c/util.c implement the escaping internally.  The bzlib.h/zlib.h
# includes in grep.h are satisfied by the system headers (libz/libbz2 are
# present); no -lz/-lbz2 link is needed because the .c files do not call
# them directly (zgrep.sh handles compressed archives out-of-process).

PROG=	grep

SRCS=	file.c grep.c queue.c util.c

OBJS=	${SRCS:.c=.o}

# libbsd provides warnc(3)/fgetln(3)/getprogname(3) and the __dead2 cdefs.
ALL_LDFLAGS+=	-lbsd

all: ${PROG}

${PROG}: ${OBJS}
	${CC} ${ALL_CFLAGS} -o ${PROG} ${OBJS} ${ALL_LDFLAGS}

.c.o:
	${CC} ${ALL_CFLAGS} -c $< -o $@

clean:
	rm -f ${PROG} ${OBJS}

.PHONY: all clean