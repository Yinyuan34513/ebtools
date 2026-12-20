# Standalone build for FreeBSD base system tools (pax, cat, rm, mv).
#
# Builds without the FreeBSD src tree (no bmake/bsd.prog.mk).  On FreeBSD
# the real system headers are used; elsewhere the shims in compat/ are
# picked up automatically (see the platform detection below).
#
# Usage:
#   make            # build pax, cat, rm and mv
#   make install    # build and install all binaries into $OUTDIR (default ./out)
#   make check     # build and run the test scripts
#   make clean     # remove build artifacts
#
# Optional overrides:
#   CC=clang        # compiler (default: cc)
#   CFLAGS=...     # extra flags appended to the defaults
#   WITH_LIBBSD=0   # disable libbsd even when pkg-config finds it
#   OUTDIR=./out     # install destination (default ./out)

PROGS=	pax cat rm mv rmdir realpath pwd dd sleep ln echo ls timeout \
	date kill false grep find tail tee tty which yes fortune
SUBDIRS=	pax cat rm mv rmdir realpath pwd dd sleep ln echo ls timeout \
	date kill false grep find tail tee tty which yes fortune

OUTDIR?=	./out

COMPATDIR=	$(CURDIR)/compat

# Platform detection: use the compat shims off FreeBSD.
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),FreeBSD)
COMPATFLAGS :=
else
COMPATFLAGS := -isystem $(COMPATDIR) -include $(COMPATDIR)/compat.h
endif

# libbsd (provides fgetln, bsd_getopt, strmode, ... on non-FreeBSD systems).
HAVE_LIBBSD := $(shell pkg-config --exists libbsd-overlay 2>/dev/null && echo 1 || echo 0)
ifeq ($(HAVE_LIBBSD),1)
ifeq ($(WITH_LIBBSD),0)
LIBBSD_CPPFLAGS :=
LIBBSD_LDLIBS :=
else
LIBBSD_CPPFLAGS := $(shell pkg-config --cflags libbsd-overlay)
LIBBSD_LDLIBS := $(shell pkg-config --libs libbsd-overlay)
endif
else
LIBBSD_CPPFLAGS :=
LIBBSD_LDLIBS :=
endif

ALL_CFLAGS := -O2 -Wall $(COMPATFLAGS) $(LIBBSD_CPPFLAGS) $(CFLAGS)
ALL_LDFLAGS := $(LIBBSD_LDLIBS) $(LDFLAGS)

export CC ALL_CFLAGS ALL_LDFLAGS

all: $(SUBDIRS)

pax cat rm mv rmdir realpath pwd dd sleep ln echo ls timeout \
date kill false grep find tail tee tty which yes fortune:
	@$(MAKE) -C $@

check: all
	@cd pax/tests && ./pax_test.sh
	@cd cat/tests && ./cat_extra_test.sh
	@cd rm/tests && ./rm_test.sh
	@cd mv/tests && ./mv_test.sh
	@cd rmdir/tests && ./rmdir_test.sh
	@cd pwd/tests && ./pwd_test.sh
	@cd dd/tests && ./dd2_test.sh
	@cd ls/tests && ./ls_tests.sh
	@cd timeout/tests && ./timeout_test.sh
	@cd date/tests && ./format_string_test.sh
	@cd grep/tests && ./grep_freebsd_test.sh
	@cd find/tests && ./find_test.sh
	@cd tail/tests && ./tail_test.sh
	@cd tee/tests && ./tee_test.sh
	@cd yes/tests && ./yes_test.sh
	@echo "All tests passed."

install: all
	@mkdir -p $(OUTDIR)
	@for p in $(filter-out fortune,$(PROGS)); do \
		echo "installing $$p -> $(OUTDIR)/"; \
		install -m 755 $$p/$$p $(OUTDIR)/$$p || cp $$p/$$p $(OUTDIR)/$$p; \
	done
	@for p in fortune/fortune/fortune fortune/strfile/strfile fortune/unstr/unstr; do \
		echo "installing $$p -> $(OUTDIR)/"; \
		install -m 755 $$p $(OUTDIR)/ || cp $$p $(OUTDIR)/; \
	done
	@echo "Installed tools into $(OUTDIR)."

clean:
	@for d in $(SUBDIRS); do $(MAKE) -C $$d clean; done

.PHONY: all check install clean $(SUBDIRS)