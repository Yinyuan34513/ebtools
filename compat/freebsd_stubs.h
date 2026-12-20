/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Compatibility shims for FreeBSD base system tools on non-FreeBSD systems.
 *
 * Forced into every translation unit via -include from the Makefile (see
 * compat.h).  Provides the FreeBSD-only file-flag, whiteout, signal and
 * statfs interfaces used by bin/rm and bin/mv.  Where the base system
 * offers real kernel support (chflags(2), undelete(2), whiteouts) the
 * standalone builds degrade gracefully: flags become no-ops, whiteout
 * files are reported as "not found", and mount-point detection falls back
 * to a portable /proc/self/mountinfo check.
 *
 * On FreeBSD itself none of these are needed; the shims are inert because
 * every definition is guarded by __FreeBSD__ being undefined.
 */

#ifndef _STANDALONE_COMPAT_FREEBSD_STUBS_H_
#define _STANDALONE_COMPAT_FREEBSD_STUBS_H_

#if !defined(__FreeBSD__)

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/param.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

/*
 * ---------------------------------------------------------------------------
 * File flags (chflags(2))
 * ---------------------------------------------------------------------------
 * glibc's struct stat has no st_flags member and the platform has no
 * chflags(2).  rm(1)/mv(1) read st_flags and call lchflags(2)/fchflags(2);
 * we provide the constants, a zero-valued st_flags via the STANDALONE_STAT
 * macro below, and no-op flag functions so the code compiles and the flag
 * handling simply never triggers.
 */

#define	UF_SETTABLE	0x0000ffff	/* mask of owner changeable flags */
#define	UF_NODUMP	0x00000001	/* do not dump file */
#define	UF_IMMUTABLE	0x00000002	/* file may not be changed */
#define	UF_APPEND	0x00000004	/* writes to file may only append */
#define	UF_OPAQUE	0x00000008	/* directory is opaque wrt. union */
#define	UF_NOUNLINK	0x00000010	/* file may not be removed or renamed */
#define	UF_SYSTEM	0x00000080	/* Windows system file bit */
#define	UF_SPARSE	0x00000100	/* sparse file */
#define	UF_OFFLINE	0x00000200	/* file is offline */
#define	UF_REPARSE	0x00000400	/* Windows reparse point file bit */
#define	UF_ARCHIVE	0x00000800	/* file needs to be archived */
#define	UF_READONLY	0x00001000	/* Windows readonly file bit */
#define	UF_NOCACHE	0x00002000	/* don't cache file data (NFSv4) */
#define	UF_HIDDEN	0x00008000	/* file is hidden */

#define	SF_SETTABLE	0xffff0000	/* mask of superuser changeable flags */
#define	SF_ARCHIVED	0x00010000	/* file is archived */
#define	SF_IMMUTABLE	0x00020000	/* file may not be changed */
#define	SF_APPEND	0x00040000	/* writes to file may only append */
#define	SF_NOUNLINK	0x00100000	/* file may not be removed or renamed */
#define	SF_SNAPSHOT	0x00200000	/* snapshot inode */

typedef unsigned long fflags_t;

/*
 * rm.c/mv.c read and write st_flags (and pass &sb to lstat(2)/stat(2)).
 * glibc's struct stat has no such member and the platform has no chflags(2),
 * so on non-FreeBSD systems we define a composite type carrying a zeroed
 * st_flags alongside the real stat; the flag-handling code paths are then
 * inert (no flags are ever reported as set) while lstat(2)/stat(2) still
 * fill the embedded real stat through the STANDALONE_STAT_S() cast.
 *
 * Use:  STANDALONE_STAT_DECL   (instead of `struct stat sb;`)
 *        STANDALONE_STAT_S(sb) (where &sb goes to lstat(2)/stat(2))
 */
struct standalone_stat {
	struct stat s_st;
	fflags_t st_flags;
};

#define STANDALONE_STAT_DECL	struct standalone_stat
#define STANDALONE_STAT_S(st)	((st).s_st)
#define STANDALONE_STAT		struct standalone_stat

/*
 * Access the real stat fields through a STANDALONE_STAT pointer.  Used in
 * mv.c's fastcopy() where sbp->st_mode / st_uid / st_gid / st_atim / st_mtim
 * refer to the embedded real stat.  Yields a pointer to the embedded struct
 * stat so the call sites' ->st_mode remains valid.
 */
#define STANDALONE_STAT_FIELDS(sp) (&((sp)->s_st))

#ifndef STANDALONE_NO_CHFLAGS_DECL
#define STANDALONE_NO_CHFLAGS_DECL 1
int chflags(const char *, int);
int lchflags(const char *, int);
int fchflags(int, int);
char *fflagstostr(u_long flags);
#endif

/*
 * ---------------------------------------------------------------------------
 * Whiteouts (S_IFWHT / undelete(2))
 * ---------------------------------------------------------------------------
 * Whiteouts are a ZFS/union filesystem concept with no Linux equivalent.
 * Standalone builds report whiteout files as "not found" (rm -f succeeds,
 * rm without -f warns) via the STANDALONE_UNDELETE macro below.
 */

#ifndef S_IFWHT
#define	S_IFWHT	0160000	/* whiteout */
#endif

#ifndef S_ISWHT
#define	S_ISWHT(m)	(((m) & 0170000) == 0160000)	/* whiteout */
#endif

#ifndef STANDALONE_NO_UNDELETE_DECL
#define STANDALONE_NO_UNDELETE_DECL 1
int undelete(const char *path);
#endif

#ifndef __unused
#if defined(__GNUC__)
#define __unused __attribute__((__unused__))
#else
#define __unused
#endif
#endif

/*
 * ---------------------------------------------------------------------------
 * statfs mount-point detection
 * ---------------------------------------------------------------------------
 * mv(1) checks whether a path is a mount point before cross-device copy.
 * FreeBSD's statfs(2) fills f_mntonname; glibc's struct statfs has no such
 * member.  We provide a FreeBSD-shaped statfs and a portable
 * STANDALONE_IS_MOUNTPOINT() that reads /proc/self/mountinfo instead.
 */

#ifndef STANDALONE_STATFS_DEFINED
#define STANDALONE_STATFS_DEFINED 1

struct statfs {
	uint32_t f_version;
	uint32_t f_type;
	uint64_t f_flags;
	uint64_t f_bsize;
	uint64_t f_iosize;
	uint64_t f_blocks;
	uint64_t f_bfree;
	int64_t	 f_bavail;
	uint64_t f_files;
	int64_t	 f_ffree;
	uint64_t f_syncwrites;
	uint64_t f_asyncwrites;
	uint64_t f_syncreads;
	uint64_t f_asyncreads;
	uint32_t f_nvnodelistsize;
	uint32_t f_spare0;
	uint64_t f_spare[9];
	uint32_t f_namemax;
	uid_t	 f_owner;
	fsid_t	 f_fsid;
	char	 f_charspare[80];
	char	 f_fstypename[16];	/* MFSNAMELEN */
	char	 f_mntfromname[1024];	/* MNAMELEN */
	char	 f_mntonname[1024];	/* MNAMELEN */
};

int statfs(const char *, struct statfs *);
int fstatfs(int, struct statfs *);
int getmntinfo(struct statfs **, int);

#endif /* STANDALONE_STATFS_DEFINED */

/* Portable mount-point check via /proc/self/mountinfo. */
int standalone_is_mountpoint(const char *path);

/*
 * ---------------------------------------------------------------------------
 * POSIX.1e ACLs (mv's preserve_fd_acls)
 * ---------------------------------------------------------------------------
 * FreeBSD's ACL API is acl_get_fd_np/acl_set_fd_np/acl_is_trivial_np with
 * ACL_TYPE_NFS4; Linux's libacl offers only POSIX.1e (acl_get_fd/acl_set_fd,
 * which take no type argument) and no trivial test.  We reuse libacl's real
 * acl_t/acl_type_t types and add only the FreeBSD-specific entry points,
 * mapping them onto libacl; NFS4 ACLs are unsupported, so that path is a
 * no-op and POSIX ACLs are preserved where the filesystem supports them.
 *
 * Requires <sys/acl.h> (libacl) to have been included; mv.c includes it.
 */

#ifdef STANDALONE_WITH_ACL

/*
 * Pull in libacl's real acl_t/acl_type_t/acl_free(3) so the shim below
 * extends rather than conflicts with them.  Only compiled when the tool
 * actually uses ACLs (mv, via -DSTANDALONE_WITH_ACL); pax/cat/rm build
 * without libacl.
 */
#if defined(__linux__) && !defined(__FreeBSD__)
#include <sys/acl.h>
#endif

/* FreeBSD-only ACL type value; libacl defines neither. */
#define	ACL_TYPE_NFS4	0x00000004

/*
 * FreeBSD pathconf values for ACL support detection; glibc's confname.h
 * does not define them.  The values are FreeBSD-specific and irrelevant
 * here (acl_get_fd_np() below ignores NFS4 and defers to libacl for
 * POSIX.1e), but the names must exist for mv.c to compile.
 */
#ifndef _PC_ACL_EXTENDED
#define _PC_ACL_EXTENDED 100000
#endif
#ifndef _PC_ACL_NFS4
#define _PC_ACL_NFS4 100001
#endif

acl_t acl_get_fd_np(int fd, acl_type_t type);
int acl_set_fd_np(int fd, acl_t acl, acl_type_t type);
int acl_is_trivial_np(acl_t acl, int *trivialp);

#endif /* STANDALONE_WITH_ACL */

/*
 * ---------------------------------------------------------------------------
 * paths.h extensions used by mv's cross-device copy
 * ---------------------------------------------------------------------------
 * mv(1) exec's /bin/cp and /bin/rm for non-regular files.  libbsd's
 * <bsd/paths.h> does not define these; provide them when absent.
 */
#ifndef _PATH_CP
#define _PATH_CP "/bin/cp"
#endif
#ifndef _PATH_RM
#define _PATH_RM "/bin/rm"
#endif

/*
 * ---------------------------------------------------------------------------
 * dd(1) support: nitems(9), DEFFILEMODE, FIODTYPE device-type probing
 * ---------------------------------------------------------------------------
 * dd uses nitems() to count array elements, DEFFILEMODE as the default
 * output mode, and the FreeBSD-specific FIODTYPE ioctl to classify tape vs
 * disk vs memory devices on character/block descriptors.  None of these
 * exist on glibc/Linux, so provide shims: nitems()/DEFFILEMODE as macros,
 * and standalone_fdtype() (used by dd.c's getfdtype()) which falls back to
 * a portable stat/lseek-based classification off FreeBSD.
 */

#ifndef nitems
#define nitems(x) \
	((sizeof(x) / sizeof(0 [x])) / ((size_t)(!(sizeof(x) % sizeof(0 [x])))))
#endif

#ifndef DEFFILEMODE
#define DEFFILEMODE (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH)
#endif

/*
 * FreeBSD device type bits (sys/conf.h) returned by the FIODTYPE ioctl.
 * Off FreeBSD the ioctl is unavailable; standalone_fdtype() returns 0 (no
 * type bits), so tape/disk special files are classified by S_ISCHR/S_ISBLK
 * alone and treated as seekable unless a pipe is detected via lseek().
 */
#define D_TAPE 0x0001
#define D_DISK 0x0002
#define D_MEM  0x0008

/*
 * ---------------------------------------------------------------------------
 * ls(1) support: MAXPATHLEN, fflagstostr(3), MAC labels, ACL pathconf
 * ---------------------------------------------------------------------------
 * ls uses MAXPATHLEN (FreeBSD's name for PATH_MAX), fflagstostr(3) to render
 * file flags, the MAC framework for -Z labels, and acl_get_link_np(3)/
 * acl_is_trivial_np(3) with _PC_ACL_* pathconf values for the ACL '+'
 * indicator.  None exist on glibc/Linux, so provide shims: MAXPATHLEN as a
 * macro, fflagstostr() as a no-op returning an empty string (glibc has no
 * st_flags), and standalone_no_mac()/standalone_no_aclpathconf() used by the
 * NO_MAC and ACL-shim code paths in ls.
 */

#ifndef MAXPATHLEN
#define MAXPATHLEN PATH_MAX
#endif

#ifndef NODEV
#define NODEV ((dev_t)(-1))
#endif

#ifndef STANDALONE_NO_FFLAGSTOSTR_DECL
#define STANDALONE_NO_FFLAGSTOSTR_DECL 1
char *fflagstostr(u_long flags);
#endif

/*
 * MAC framework (sys/mac.h): ls -Z shows MAC labels.  Off FreeBSD there is
 * no MAC framework; ls.c's NO_MAC path prints "-" instead, so no function
 * shims are needed here.
 */

/*
 * ACL pathconf values (FreeBSD sys/sys/unistd.h) and the link-level ACL
 * entry points ls's aclmode() uses.  Off FreeBSD, lpathconf(_PC_ACL_*)
 * returns -1/EINVAL (no ACL support detected), so aclmode() bails out
 * before reaching acl_get_link_np(); the declarations below exist so the
 * code compiles, and the implementations are unreachable no-ops.  They are
 * only declared when the ACL shim is enabled (ls passes -DSTANDALONE_WITH_
 * ACL), since acl_t itself comes from libacl's <sys/acl.h>.
 */
#ifndef _PC_ACL_EXTENDED
#define _PC_ACL_EXTENDED 100000
#endif
#ifndef _PC_ACL_NFS4
#define _PC_ACL_NFS4 100001
#endif

#ifdef STANDALONE_WITH_ACL
acl_t acl_get_link_np(const char *path, acl_type_t type);
int acl_set_link_np(const char *path, acl_t acl, acl_type_t type);
int acl_is_trivial_np(acl_t acl, int *trivialp);
#endif

int standalone_fdtype(int fd);

/*
 * ---------------------------------------------------------------------------
 * timeout(1) support: procctl(2) reaper interface and sys_signame/sys_nsig
 * ---------------------------------------------------------------------------
 * timeout uses the FreeBSD-specific procctl(2) reaper interface to reap
 * grandchildren and signal the whole descendant subtree, plus the FreeBSD
 * libc extensions sys_signame[]/sys_nsig for signal names.  None exist on
 * glibc/Linux, so provide shims:
 *
 *   - procctl(): a portable reaper emulation declared in <sys/procctl.h>
 *     (compat/sys/procctl.h) and implemented in freebsd_stubs.c.  PROC_REAP_
 *     ACQUIRE/RELEASE are no-ops; PROC_REAP_KILL walks /proc and signals
 *     every descendant of the calling process (matching FreeBSD's semantics
 *     of killing the whole subtree); PROC_REAP_STATUS reports the count of
 *     living descendants.
 *   - sys_signame[]/sys_nsig: a portable signal-name table built from the
 *     standard signal numbers.
 *
 * The reaper emulation is best-effort: it cannot prevent grandchildren from
 * being reparented to init before timeout can signal them, but it signals
 * all currently-living descendants, which covers the common case.
 */

#include <sys/procctl.h>

/*
 * FreeBSD libc extensions: sys_signame[] maps signal number to short name,
 * sys_nsig is the table size.  Built portably from the standard signals.
 */
#ifndef _STANDALONE_SYS_SIGNAME_DECLARED
#define _STANDALONE_SYS_SIGNAME_DECLARED
extern const char *const sys_signame[];
extern const int sys_nsig;
#endif

/*
 * FreeBSD signal extensions used by timeout(1):
 *   - SIGEMT (signal 7, "EMT instruction"): a BSD signal with no Linux
 *     counterpart.  On Linux signal 7 is SIGBUS, so defining SIGEMT to 7
 *     would collide with SIGBUS in timeout's sig_handler() switch; instead
 *     map it to a value no real signal uses (33, just past the standard
 *     range) so the case compiles and is simply never matched.
 *   - str2sig(3)/sig2str(3): convert between signal names and numbers.
 *     Implemented portably in freebsd_stubs.c over sys_signame[].
 *   - SIG2STR_MAX: buffer size required by sig2str(3).
 */
#ifndef SIGEMT
#if defined(__linux__) && !defined(__FreeBSD__)
#define SIGEMT 33	/* no real signal; avoids colliding with SIGBUS(7) */
#else
#define SIGEMT 7
#endif
#endif

#ifndef SIG2STR_MAX
#define SIG2STR_MAX 32
#endif

#ifndef _STANDALONE_STR2SIG_DECLARED
#define _STANDALONE_STR2SIG_DECLARED
int sig2str(int signum, char *str);
int str2sig(const char *__restrict str, int *__restrict pnum);
#endif

/*
 * ---------------------------------------------------------------------------
 * find(1) support: extattr(2) family and SIGINFO
 * ---------------------------------------------------------------------------
 * find's -xattr/-xattrname tests use the FreeBSD extattr(2) family, and
 * its status-request handler uses SIGINFO.  Linux has no extattr(2) (it
 * uses POSIX xattr(2) with plain string namespace names) and no SIGINFO.
 * The extattr shims are implemented over Linux's getxattr(2)/listxattr(2)
 * in freebsd_stubs.c (user namespace only); SIGINFO maps to SIGPOLL so the
 * handler simply never fires.
 */
#ifndef SIGINFO
#define SIGINFO SIGPOLL
#endif

#ifndef _STANDALONE_EXTATTR_DECLARED
#define _STANDALONE_EXTATTR_DECLARED
int extattr_get_file(const char *path, int attrnamespace,
    const char *attrname, void *data, size_t dataspace);
int extattr_get_link(const char *path, int attrnamespace,
    const char *attrname, void *data, size_t dataspace);
int extattr_list_file(const char *path, int attrnamespace,
    void *data, size_t dataspace);
int extattr_list_link(const char *path, int attrnamespace,
    void *data, size_t dataspace);
#endif

#endif /* !__FreeBSD__ */

#endif /* !_STANDALONE_COMPAT_FREEBSD_STUBS_H_ */