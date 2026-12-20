# Standalone build for fortune (FreeBSD base system tool suite).
#
# The fortune suite has three programs and a data directory:
#   fortune/   - fortune(6): print a random fortune
#   strfile/   - strfile(8): build the random-access index for a fortune file
#   unstr/     - unstr(1):   strip the index from a fortune file
#   datfiles/  - freebsd-tips: sample fortune data (built by strfile)
#
# Invoked by the top-level Makefile (which supplies ALL_CFLAGS / ALL_LDFLAGS
# with the compat shims and libbsd link flags).  Can also be run directly
# after setting those variables, e.g.:
#   make -C fortune ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
#          ALL_LDFLAGS="-lbsd"
#
# The tools include <sys/endian.h> (FreeBSD); the compat shim forwards to
# glibc's <endian.h>.  fortune/pathnames.h uses _PATH_LOCALBASE from
# FreeBSD's <paths.h>, provided by the compat shim.  strfile uses
# MAXPATHLEN (compat shim).  No other FreeBSD-specific interfaces.

SUBDIRS=	fortune strfile unstr datfiles

all: ${SUBDIRS}

fortune strfile unstr datfiles:
	@$(MAKE) -C $@

clean:
	@for d in $(SUBDIRS); do $(MAKE) -C $$d clean; done

.PHONY: all clean fortune strfile unstr datfiles