/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Compatibility shim for FreeBSD base system tools on non-FreeBSD systems.
 *
 * Forced into every translation unit via -include from the Makefile.
 * Provides:
 *   - sys/sysmacros.h (makedev/major/minor) on glibc >= 2.25
 *   - sys/mtio.h (struct mtop / struct mtget, MTIOCTOP / MTIOCGET)
 *   - FreeBSD wctype extension iswascii()
 *   - MAXPHYS, _PATH_DEFTAPE, QUAD_MAX/QUAD_MIN
 *   - __unused, __dead2, MIN, MAX, SSIZE_MAX
 *
 * On FreeBSD itself none of these are needed (the real system headers
 * provide everything), but the shims are harmless there too.
 */

#ifndef _STANDALONE_COMPAT_H_
#define _STANDALONE_COMPAT_H_

/*
 * copy_file_range(2) is a GNU/Linux extension; request it unconditionally
 * so base tools compile against the real syscall instead of a fallback.
 */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <sys/types.h>
#include <sys/stat.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

/*
 * glibc >= 2.25 no longer pulls makedev()/major()/minor() in via
 * <sys/types.h>; include the real header when it exists.
 */
#if defined(__linux__) && !defined(__FreeBSD__)
#include <sys/sysmacros.h>
#endif

/*
 * FreeBSD wctype extension: iswascii().  Mirrors include/wctype.h in the
 * base system.
 */
#ifndef iswascii
#define iswascii(wc)	(((wc) & ~0x7F) == 0)
#endif

/*
 * FreeBSD locale extension: nl_langinfo(D_MD_ORDER) returns the month/day
 * order of the LC_TIME locale ("md" or "dm").  Not available on other
 * systems; gen_subs.c falls back to a default when this is undefined.
 */
#ifndef D_MD_ORDER
#define STANDALONE_NO_D_MD_ORDER 1
#endif

/* MAXPHYS: base system value (1 MiB); only used for buffer sizing. */
#ifndef MAXPHYS
#define MAXPHYS (1024 * 1024)
#endif

/* FreeBSD extensions in <paths.h> and <limits.h> used by base tools. */
#ifndef _PATH_DEFTAPE
#define _PATH_DEFTAPE "/dev/sa0"
#endif

/*
 * lpathconf(3): FreeBSD provides this as a symlink-path variant of
 * pathconf(3); glibc has no equivalent.  ls's aclmode() uses it to probe
 * ACL support; off FreeBSD the shim returns -1/EINVAL so no ACL support is
 * ever detected and the ACL '+' indicator is simply omitted.
 */
#ifndef _STANDALONE_LPATHCONF_DECLARED
#define _STANDALONE_LPATHCONF_DECLARED
long lpathconf(const char *path, int name);
#endif

#ifndef QUAD_MAX
#define QUAD_MAX INT64_MAX
#endif

#ifndef QUAD_MIN
#define QUAD_MIN INT64_MIN
#endif

/*
 * FreeBSD <limits.h> off_t bounds, used by dd for overflow checks.  On
 * LP64 systems off_t is 64-bit, matching LONG_MAX/LONG_MIN.
 */
#ifndef OFF_MAX
#define OFF_MAX LONG_MAX
#endif

#ifndef OFF_MIN
#define OFF_MIN LONG_MIN
#endif

/*
 * FreeBSD strmode(3): print the mode bits of a file into a human-readable
 * string.  Provided by libbsd (strmode@@LIBBSD_0.1) when available; the
 * declaration is needed because base tools include only <string.h>.
 */
#ifndef _STANDALONE_STRMODE_DECLARED
#define _STANDALONE_STRMODE_DECLARED
void strmode(mode_t mode, char *p);
#endif

/*
 * libbsd's fgetln(3) and bsd_getopt(3).  The base system provides these in
 * libc; elsewhere libbsd supplies them, but the declarations live in
 * <bsd/stdio.h> / <bsd/unistd.h> which base tools do not include.
 */
#ifndef _STANDALONE_FGETLN_DECLARED
#define _STANDALONE_FGETLN_DECLARED
char *fgetln(FILE *fp, size_t *lenp);
#endif

#ifndef _STANDALONE_BSD_GETOPT_DECLARED
#define _STANDALONE_BSD_GETOPT_DECLARED
int bsd_getopt(int argc, char *const argv[], const char *shortopts);
extern int optreset;
/* Route getopt(3) calls to bsd_getopt(3), as the base system's libc does. */
#undef getopt
#define getopt(argc, argv, optstr) bsd_getopt(argc, argv, optstr)
#endif

/*
 * FreeBSD cdefs extensions: __unused, __dead2, __noreturn.
 */
#ifndef __unused
#define __unused	__attribute__((__unused__))
#endif

#ifndef __dead2
#if defined(__GNUC__)
#define __dead2	__attribute__((__noreturn__))
#else
#define __dead2
#endif
#endif

/*
 * FreeBSD <sys/param.h> min/max macros, used by base tools for buffer
 * sizing.  Guarded so a real <sys/param.h> that defines them wins.
 */
#ifndef MIN
#define MIN(a, b) (((a) < (b) ? (a) : (b)))
#endif
#ifndef MAX
#define MAX(a, b) (((a) > (b) ? (a) : (b)))
#endif

/*
 * FreeBSD <sys/mount.h> mount flags, used by find (-fstype local/rdonly)
 * and tail (skip non-local filesystems in -f follow mode).  Off FreeBSD
 * the values are meaningless but must exist for the code to compile; the
 * statfs() shim returns ENOSYS, so these flags are never actually tested
 * against a real mount.
 */
#ifndef MNT_LOCAL
#define MNT_LOCAL 0x00000001
#endif
#ifndef MNT_RDONLY
#define MNT_RDONLY 0x00000002
#endif

/*
 * FreeBSD <sys/extattr.h> extended-attribute namespace constants, used by
 * find's -xattr/-xattrname tests.  Linux has no extattr(2) interface (it
 * uses POSIX xattr(2) with plain string namespace names instead); the
 * single "user" namespace keeps those tests compiling and functional via
 * the getxattr(2)/listxattr(2) shims in freebsd_stubs.c.
 */
#ifndef EXTATTR_NAMESPACE_EMPTY
#define EXTATTR_NAMESPACE_EMPTY (-1)
#endif
#ifndef EXTATTR_NAMESPACE_USER
#define EXTATTR_NAMESPACE_USER 1
#endif
#ifndef EXTATTR_NAMESPACE_SYSTEM
#define EXTATTR_NAMESPACE_SYSTEM 2
#endif
#ifndef EXTATTR_NAMESPACE_NAMES
#define EXTATTR_NAMESPACE_NAMES { "", "user", "system" }
#endif
#ifndef EXTATTR_GET_FILE
#define EXTATTR_GET_FILE 1
#endif
#ifndef EXTATTR_GET_LINK
#define EXTATTR_GET_LINK 2
#endif
#ifndef EXTATTR_LIST_FILE
#define EXTATTR_LIST_FILE 3
#endif
#ifndef EXTATTR_LIST_LINK
#define EXTATTR_LIST_LINK 4
#endif

/*
 * ---------------------------------------------------------------------------
 * grep(1) support: MAP_NOCORE/MAP_NOSYNC mmap flags
 * ---------------------------------------------------------------------------
 * grep's file.c uses the FreeBSD mmap flags MAP_NOCORE/MAP_NOSYNC to avoid
 * paging in mapped files that may not be fully present.  Linux's mmap(2)
 * has no such flags (MAP_POPULATE is the closest analogue but changes
 * semantics), so define them to 0 where missing: the flags are simply
 * ignored by the Linux kernel.
 */
#ifndef MAP_NOCORE
#define MAP_NOCORE 0
#endif
#ifndef MAP_NOSYNC
#define MAP_NOSYNC 0
#endif

/*
 * ---------------------------------------------------------------------------
 * yes(1) support: ARG_MAX
 * ---------------------------------------------------------------------------
 * yes's MAXBUF uses ARG_MAX from FreeBSD's <sys/param.h>; glibc's
 * <limits.h> does not define it.  Provide the Linux value (commonly
 * 2097152 on modern kernels, but the exact value only bounds a buffer
 * size, so a generous constant is fine).
 */
#ifndef ARG_MAX
#define ARG_MAX 2097152
#endif

/*
 * SSIZE_MAX: POSIX limit, provided by <limits.h> on most systems but not
 * guaranteed by the C standard.
 */
#ifndef SSIZE_MAX
#define SSIZE_MAX ((ssize_t)(SIZE_MAX >> 1))
#endif

/*
 * ---------------------------------------------------------------------------
 * nitems(9): array element count, used by date and find.
 * ---------------------------------------------------------------------------
 * FreeBSD's <sys/param.h> provides nitems(); glibc does not.  The expression
 * divides out the array length and rejects non-array types at compile time
 * (same trick as the base system's cross-build headers).
 */
#ifndef nitems
#define nitems(x) \
	((sizeof(x) / sizeof(0 [x])) / ((size_t)(!(sizeof(x) % sizeof(0 [x])))))
#endif

/*
 * ---------------------------------------------------------------------------
 * fortune/strfile/unstr support: sys/endian.h, _PATH_LOCALBASE, MFSNAMELEN
 * ---------------------------------------------------------------------------
 * fortune's tools include <sys/endian.h>, a FreeBSD header; glibc provides
 * the same byte-swap macros in <endian.h>, so a compat/sys/endian.h shim
 * (in this directory) forwards to it.  fortune/pathnames.h uses
 * _PATH_LOCALBASE from FreeBSD's <paths.h>, which glibc lacks.  find.h
 * probes MFSNAMELEN/MFSTYPENAMELEN to decide whether struct statfs has
 * f_fstypename; our FreeBSD-shaped statfs (freebsd_stubs.h) does, so define
 * the probe macros to match.
 */
#ifndef _PATH_LOCALBASE
#define _PATH_LOCALBASE "/usr/local"
#endif

#ifndef MFSNAMELEN
#define MFSNAMELEN 16
#endif

#ifndef MFSTYPENAMELEN
#define MFSTYPENAMELEN 16
#endif

/*
 * ---------------------------------------------------------------------------
 * fortune(1) support: REG_BASIC, d_namlen, flock
 * ---------------------------------------------------------------------------
 * fortune.c uses three FreeBSD-only interfaces:
 *   - REG_BASIC from <regex.h>: glibc's POSIX regex has no such flag
 *     (basic regex is the default, cflags == 0).
 *   - d_namlen from struct dirent: FreeBSD provides the stored name
 *     length; glibc's dirent has only d_name (and d_inode/d_type).
 *   - flock(2): available on Linux via <sys/file.h>, but fortune.c does
 *     not include it (FreeBSD's <sys/file.h> is pulled in indirectly by
 *     <fcntl.h> there); the standalone build adds the include.
 */
#ifndef REG_BASIC
#define REG_BASIC 0
#endif

/*
 * glibc's struct dirent has no d_namlen; rewrite the two uses in fortune.c
 * to strlen(d_name) via a guarded macro so the source stays close to the
 * original.  (A function-like macro cannot expand inside ->d_namlen, so the
 * source is patched directly instead.)
 */
#define STANDALONE_D_NAMELEN(dirent) strlen((dirent)->d_name)

/*
 * ---------------------------------------------------------------------------
 * find(1) support: MAXLOGNAME
 * ---------------------------------------------------------------------------
 * find's ls.c sizes its user-name buffer with MAXLOGNAME from FreeBSD's
 * <sys/param.h>; glibc does not define it.  The value only bounds a
 * display buffer (user_from_uid(3) truncates to it), so 32 matches the
 * common login-name limit.
 */
#ifndef MAXLOGNAME
#define MAXLOGNAME 32
#endif

/*
 * FreeBSD-only file-flag, whiteout, signal, statfs and ACL interfaces used
 * by bin/rm and bin/mv (chflags(2), undelete(2), S_IFWHT, SIGINFO,
 * statfs(2).f_mntonname, acl_get_fd_np(3), ...).  Inert on FreeBSD.
 */
#include "freebsd_stubs.h"

#endif /* !_STANDALONE_COMPAT_H_ */