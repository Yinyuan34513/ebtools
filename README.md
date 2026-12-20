ebtools - Extract Bsd TOOLS:
------------------------
Standalone builds of selected FreeBSD base system tools, extracted from
the FreeBSD source tree.

The tools build with a plain C compiler and make(1); no bmake, no
bsd.prog.mk and no full source tree are required.  On FreeBSD itself the
real system headers are used and no compatibility shims are activated;
on other systems (typically Linux with glibc) the shims in compat/
provide the FreeBSD base system extensions the tools rely on, degrading
gracefully where kernel support does not exist.

For copyright information, please see the file LICENSE in this directory.
Additional copyright information exists for some sources - please see the
specific source files for more information.

Tools:
------
| Directory | Source in tree | Description |
| --------- | ----------------------------- | ----------- |
| pax | bin/pax/ | Archive tool supporting tar, cpio and pax formats. |
| cat | bin/cat/ | Concatenate and print files. |
| rm | bin/rm/ | Remove files. |
| mv | bin/mv/ | Move (rename) files. |
| rmdir | bin/rmdir/ | Remove empty directories (-p removes parents). |
| realpath | bin/realpath/ | Resolve printed paths to absolute paths. |
| pwd | bin/pwd/ | Print the working directory (-L logical, -P physical). |
| dd | bin/dd/ | Copy and convert files; built with NO_CASPER. |
| sleep | bin/sleep/ | Delay for a specified amount of time; built with NO_CASPER. |
| ln | bin/ln/ | Create hard links or symbolic links. |
| echo | bin/echo/ | Display lines of text; built with NO_CASPER. |
| ls | bin/ls/ | List directory contents; --color via termcap (tinfo), MAC/flags/birthtime stubbed. |
| timeout | bin/timeout/ | Run a command with a time limit; procctl reaper emulated via /proc. |
| date | bin/date/ | Display or set the system date and time. |
| kill | bin/kill/ | Send a signal to a process; str2sig/sig2str shimmed. |
| false | usr.bin/false/ | Return exit code 1 (no FreeBSD-specific interfaces). |
| grep | usr.bin/grep/ | Pattern matching; WITH_INTERNAL_NOSPEC, MAP_NOCORE/NOSYNC stubbed. |
| find | usr.bin/find/ | File search; POSIXLY_CORRECT set for getopt, extattr/statfs stubbed. |
| fortune | usr.bin/fortune/ | fortune/strfile/unstr suite; sys/endian.h shimmed. |
| tail | usr.bin/tail/ | Last part of files; NO_CASPER, kqueue falls back to polling. |
| tee | usr.bin/tee/ | Write stdin to files and stdout; NO_CASPER/NO_UDOM. |
| tty | usr.bin/tty/ | Print the terminal name of stdin. |
| which | usr.bin/which/ | Locate a command in PATH. |
| yes | usr.bin/yes/ | Print an argument repeatedly; NO_CASPER. |
| compat | (new) | Compatibility shims for non-FreeBSD systems. |

Requirements:
--------------
* A C compiler (gcc or clang)
* GNU make
* On non-FreeBSD systems:
  * libbsd development files (libbsd-dev on Debian/Ubuntu, libbsd-devel
    on RPM-based systems).  Provides fgetln(3), bsd_getopt(3),
    strmode(3) and related functions.  Detected automatically via
    pkg-config.
  * For mv and ls: libacl development files (libacl1-dev on Debian/Ubuntu,
    libacl-devel on RPM-based systems).  Provides POSIX.1e ACL
    preservation on cross-device copies (mv) and the ACL '+' indicator
    (ls).  Detected automatically.
  * For ls: ncurses/tinfo development files (libncurses-dev on
    Debian/Ubuntu, ncurses-devel on RPM-based systems).  Provides
    tgetent(3)/tgetstr(3)/tputs(3)/tgoto(3) for --color termcap output.

Building:
----------
The Makefile in this directory supports the following targets:

    make            build pax, cat, rm, mv, rmdir, realpath, pwd, dd,
                    sleep, ln, echo, ls and timeout
    make install    build and install all binaries into $OUTDIR (default ./out)
    make check      build and run the test scripts (requires ATF, see Tests)
    make clean      remove build artifacts

Overrides:

    make CC=clang CFLAGS="-O2 -march=native"     custom compiler/flags
    make WITH_LIBBSD=0                           force-disable libbsd

Each subdirectory can also be built on its own once the top-level
variables are supplied (the top-level Makefile exports them):

    make -C pax ALL_CFLAGS="-O2 -isystem ../compat -include ../compat/compat.h" \
             ALL_LDFLAGS="-lbsd"

Compatibility shims (compat/):
-------------------------------
On non-FreeBSD systems compat/compat.h is force-included into every
translation unit via -include.  It provides the FreeBSD base system
extensions the tools rely on:

* iswascii(3) - FreeBSD wctype extension
* D_MD_ORDER - detected as absent; pax/gen_subs.c falls back to the base
  system's default month/day order
* strmode(3) - declared here, implemented by libbsd
* fgetln(3), bsd_getopt(3) - declared here, implemented by libbsd;
  getopt(3) is routed to bsd_getopt(3) as in base libc
* MAXPHYS, _PATH_DEFTAPE, QUAD_MAX/QUAD_MIN, OFF_MAX/OFF_MIN, MIN/MAX,
  SSIZE_MAX, __unused/__dead2, _PATH_CP/_PATH_RM
* nitems(9), DEFFILEMODE - used by dd; OFF_MAX/OFF_MIN for dd's overflow
  checks
* sys/sysmacros.h inclusion for makedev/major/minor on glibc >= 2.25
* sys/mtio.h - tape ioctl structures used by pax and dd

For rm, mv, dd and ls, compat/freebsd_stubs.h (included from compat.h) provides:

* File flags: UF_*/SF_* constants and chflags(2)/lchflags(2)/
  fchflags(2)/fflagstostr(3) as no-ops (glibc has no st_flags), plus a
  STANDALONE_STAT composite type so the tools' flag code compiles but
  stays inert
* Whiteouts: S_IFWHT/S_ISWHT and undelete(2) reporting ENOENT (no
  whiteout files exist off FreeBSD)
* SIGINFO mapped to SIGPOLL
* statfs(2) with a FreeBSD-shaped struct statfs (glibc's lacks
  f_mntonname); mv's mount-point check falls back to a portable
  /proc/self/mountinfo reader
* ACLs: acl_get_fd_np(3)/acl_set_fd_np(3)/acl_is_trivial_np(3) mapped
  onto libacl's POSIX.1e calls (mv and ls, via -DSTANDALONE_WITH_ACL;
  NFS4 ACLs are unsupported); acl_get_link_np(3)/acl_set_link_np(3) for
  ls's aclmode() are unreachable no-ops because lpathconf(_PC_ACL_*)
  reports no ACL support off FreeBSD
* lpathconf(3): FreeBSD's symlink-path variant of pathconf(3); returns
  -1/EINVAL off FreeBSD so no ACL support is ever detected
* MAXPATHLEN/NODEV: FreeBSD's names for PATH_MAX and the non-existent
  device value, used by ls
* dd: nitems(9)/DEFFILEMODE macros and the FIODTYPE device-type ioctl
  replaced by standalone_fdtype(), which classifies character/block
  descriptors by stat mode alone (tape detection is unavailable off
  FreeBSD)
* timeout: the procctl(2) reaper interface (PROC_REAP_*, struct
  procctl_reaper_status/procctl_reaper_kill, declared in
  compat/sys/procctl.h) emulated portably via /proc — PROC_REAP_KILL
  signals all living descendants of the caller, PROC_REAP_STATUS counts
  them; plus sys_signame[]/sys_nsig, str2sig(3)/sig2str(3) and SIGEMT
  (mapped off signal 7, which is SIGBUS on Linux)

On FreeBSD itself the real system headers are used and the shims are not
activated.

Porting notes:
---------------

### cat

The base system's cat uses Capsicum/casper for capability-mode file
access and in_kernel_copy(2) for fast copies.  Neither is available off
FreeBSD, so the standalone build defines:

* NO_CASPER - file opens go through plain open(2)
* NO_UDOM_SUPPORT - no Unix-domain socket open path
* cook_cat() keeps the full cooked-output path (-n -s -b -e -E -t -v
  -A).  The base system's version relies on its getwc(3) not moving the
  file position on error and on ungetc(3)+getwc(3) lookahead; glibc
  breaks both assumptions, so the glibc build decodes characters with
  mbrtowc(3) and emits everything through putchar(3) (mixing putwchar(3)
  and putchar(3) on one stream reorders buffered output on glibc).
  Multibyte and invalid sequences are escaped per byte under -v, matching
  the base system's output.

### pax

* gen_subs.c: nl_langinfo(D_MD_ORDER) is a FreeBSD locale extension; where
  unavailable the month/day order defaults to "md" (the base system's
  default locale value).
* cache.c: setpassent(3)/setgroupent(3) are FreeBSD libc functions;
  elsewhere they fall back to POSIX setpwent(3)/setgrent(3).
* ar_io.c/options.c: tape MTIOCTOP/MTIOCGET ioctls come from the
  compat/sys/mtio.h shim off FreeBSD.

### rm

* Reads/writes st_flags and calls lchflags(2)/fflagstostr(3); off FreeBSD
  the compat shims provide a zero-valued st_flags (via the STANDALONE_STAT
  composite type) and no-op flag functions, so the flag-handling paths
  compile but never trigger.
* Whiteout files (S_IFWHT/FTS_W/undelete(2)) are a ZFS/union filesystem
  concept with no Linux equivalent; undelete(2) reports ENOENT, so rm -f
  succeeds on them and plain rm warns.
* SIGINFO (status request) maps to SIGPOLL; the handler simply never fires
  on Linux.

### mv

* POSIX.1e ACL preservation on cross-device copies goes through
  acl_get_fd_np(3)/acl_set_fd_np(3); the compat shims map these onto
  libacl's acl_get_fd(3)/acl_set_fd(3) (which take no type argument).
  NFS4 ACLs (ACL_TYPE_NFS4) are unsupported, so that detection path is a
  no-op; acl_is_trivial_np(3) always reports "not trivial" so the ACL is
  copied (harmless for trivial ACLs).
* Mount-point detection before cross-device copy uses FreeBSD's
  statfs(2).f_mntonname; glibc's struct statfs has no such member, so the
  standalone build uses a portable /proc/self/mountinfo reader
  (standalone_is_mountpoint()).
* File flags (st_flags/fchflags(2)) are inert via the same shims as rm.
* Cross-device copies of non-regular files exec /bin/cp and /bin/rm
  (_PATH_CP/_PATH_RM, provided by the shim when libbsd's paths.h lacks
  them).

### rmdir / realpath / pwd

These three tools are small and portable; only the __dead2 attribute on
usage() needs the compat shim.  No behavioural changes off FreeBSD.

### dd

The base system's dd uses Capsicum/casper for capability-mode file access
and the FreeBSD-specific FIODTYPE ioctl (sys/filio.h, sys/conf.h,
sys/disklabel.h) to classify tape vs disk vs memory devices on character
and block descriptors.  Neither is available off FreeBSD, so the standalone
build defines:

* NO_CASPER - file opens go through plain open(2); all caph_*() and
  cap_rights_*() calls are compiled out
* getfdtype() falls back to standalone_fdtype(), which returns no
  device-type bits, so tape detection is lost (the MTIOCTOP tape paths in
  position.c remain compiled via the compat/sys/mtio.h shim but are only
  reached for write-only tape devices, which do not occur off FreeBSD)
* humanize_number(3) (progress/speed summary) and errc(3) come from libbsd
* OFF_MAX/OFF_MIN (overflow check in position.c) come from the compat shim

### sleep / echo

Both use Capsicum/casper to limit stdio and enter capability mode; neither
is available off FreeBSD, so the standalone build defines NO_CASPER (the
capsicum_helpers.h include and caph_*() calls are compiled out).  No other
behavioural changes.

### ln

Small and portable; getprogname(3)/errc(3) come from libbsd and linkat(2)/
PATH_MAX are available on glibc.  Only the __dead2 attribute on usage()
needs the compat shim.  No behavioural changes off FreeBSD.

### ls

The base system's ls uses several FreeBSD-only interfaces:

* The MAC framework (sys/mac.h) for -Z labels; disabled via NO_MAC, which
  prints "-" in place of the label (no MAC framework on Linux).
* fflagstostr(3)/st_flags for the -l flags column; disabled via NO_FFLAGS,
  which prints "-" (glibc's struct stat has no st_flags).
* acl_get_link_np(3)/acl_is_trivial_np(3) with _PC_ACL_* pathconf for the
  ACL '+' indicator; mapped onto libacl.  Off FreeBSD lpathconf(_PC_ACL_*)
  returns -1/EINVAL, so aclmode() bails out before reaching the ACL calls
  and no '+' is ever shown.
* st_birthtim for -U (birth-time sorting) and -l --time=birth; glibc's
  struct stat has no st_birthtim (birth time requires statx(2)), so
  NO_BIRTHTIME falls back to modification time.
* termcap for --color (COLORLS); provided by tinfo (ncurses) on Linux via
  tgetent(3)/tgetstr(3)/tputs(3)/tgoto(3).
* humanize_number(3), strtonum(3), getbsize(3), user_from_uid(3)/
  group_from_gid(3), getprogname(3) come from libbsd.
* MAXPATHLEN/NODEV come from the compat shim.

### timeout

The base system's timeout uses the FreeBSD-specific procctl(2) reaper
interface to reap grandchildren and signal the whole descendant subtree,
plus the FreeBSD libc extensions sys_signame[]/sys_nsig and str2sig(3)/
sig2str(3) for signal names.  None exist on glibc/Linux, so the compat
shims provide:

* procctl(2): a portable reaper emulation declared in compat/sys/procctl.h
  and implemented over /proc.  PROC_REAP_ACQUIRE/RELEASE are no-ops;
  PROC_REAP_KILL walks /proc and signals every living descendant of the
  caller (matching FreeBSD's subtree-kill semantics, best-effort — a
  grandchild reparented to init before the signal is not caught);
  PROC_REAP_STATUS reports the count of living descendants.
* sys_signame[]/sys_nsig: a portable signal-name table built from the
  standard signal numbers, with SIGEMT at its FreeBSD index (7).
* str2sig(3)/sig2str(3): portable name/number conversion over sys_signame[].
* SIGEMT: signal 7 on FreeBSD, but 7 is SIGBUS on Linux, so the shim maps
  it to 33 (a value no real signal uses) to avoid a duplicate case in
  timeout's sig_handler() switch; the case then simply never matches.

Everything else (setitimer, waitid, pipe2, sigaction, fork/execvp) is
standard POSIX and available on glibc.

Tests:
-------
The test scripts (pax/tests/pax_test.sh, cat/tests/cat_extra_test.sh,
rm/tests/rm_test.sh, mv/tests/mv_test.sh, rmdir/tests/rmdir_test.sh,
pwd/tests/pwd_test.sh, dd/tests/dd2_test.sh, ls/tests/ls_tests.sh,
timeout/tests/timeout_test.sh) are ATF-based and require the ATF test
framework (atf-check, atf-sh) plus prove for the legacy pax test.  On
systems without ATF the scripts cannot run; the tools themselves build and
function independently of it.

    # Debian/Ubuntu (if packaged):
    apt install atf-sh   # or build ATF from https://github.com/freebsd/atf

License:
---------
BSD-2-Clause/BSD-3-Clause as per the individual source files; see each
file's SPDX header and the file LICENSE in this directory.