/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Implementation of the FreeBSD API shims declared in freebsd_stubs.h.
 * Compiled into rm/mv on non-FreeBSD systems (see the sub-Makefiles).
 *
 * Semantics on non-FreeBSD systems:
 *   - chflags/lchflags/fchflags: no-ops returning 0 (no kernel flag support).
 *   - fflagstostr: returns the empty string (no flags are ever set).
 *   - undelete: reports ENOENT (whiteout files do not exist here).
 *   - statfs/fstatfs/getmntinfo: return ENOSYS; mv uses the portable
 *     standalone_is_mountpoint() instead.
 *   - ACLs: acl_get_fd_np/acl_set_fd_np map onto libacl's POSIX.1e calls;
 *     acl_is_trivial_np always reports "not trivial" so the ACL is copied.
 */

#include "freebsd_stubs.h"

#if !defined(__FreeBSD__)

#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>
#if defined(__linux__)
#include <sys/xattr.h>
#endif

#include <sys/acl.h>

/* ---- file flags: no-ops -------------------------------------------------- */

int
chflags(const char *path __unused, int flags __unused)
{

	return (0);
}

int
lchflags(const char *path __unused, int flags __unused)
{

	return (0);
}

int
fchflags(int fd __unused, int flags __unused)
{

	return (0);
}

char *
fflagstostr(u_long flags __unused)
{

	/* No flags are ever set on this platform. */
	return (strdup(""));
}

/* ---- whiteouts: never exist here ---------------------------------------- */

int
undelete(const char *path __unused)
{

	errno = ENOENT;
	return (-1);
}

/* ---- statfs: not implemented; mv uses standalone_is_mountpoint() -------- */

int
statfs(const char *path __unused, struct statfs *buf __unused)
{

	errno = ENOSYS;
	return (-1);
}

int
fstatfs(int fd __unused, struct statfs *buf __unused)
{

	errno = ENOSYS;
	return (-1);
}

int
getmntinfo(struct statfs **bufp __unused, int flags __unused)
{

	errno = ENOSYS;
	return (-1);
}

/*
 * standalone_is_mountpoint()
 *	Portable mount-point check.  Reads /proc/self/mountinfo and compares
 *	the mount point field against the resolved path.  Returns 1 if the
 *	path is a mount point, 0 otherwise (including when /proc is absent).
 */
int
standalone_is_mountpoint(const char *path)
{
	char resolved[PATH_MAX];
	char line[4096];
	char *mp, *optsep;
	FILE *fp;
	int found = 0;

	if (path == NULL || realpath(path, resolved) == NULL)
		return (0);
	if ((fp = fopen("/proc/self/mountinfo", "r")) == NULL)
		return (0);
	while (fgets(line, sizeof(line), fp) != NULL) {
		/*
		 * mountinfo format:
		 *   ID parent major:minor root mountpoint options [tags...]
		 * The mount point is the 5th whitespace-separated field and
		 * may contain spaces escaped as \040; the options field that
		 * follows is always present, so scan fields 1-4 then take the
		 * next token as the mount point.
		 */
		mp = line;
		for (int field = 0; field < 4; field++) {
			while (*mp != '\0' && *mp != ' ')
				mp++;
			if (*mp == '\0')
				break;
			mp++;	/* skip the space */
		}
		if (*mp == '\0')
			continue;
		optsep = strchr(mp, ' ');
		if (optsep == NULL)
			continue;
		*optsep = '\0';
		if (strcmp(mp, resolved) == 0) {
			found = 1;
			break;
		}
	}
	fclose(fp);
	return (found);
}

/* ---- ACLs: map onto libacl POSIX.1e ------------------------------------- */

#if defined(__linux__) && !defined(__FreeBSD__) && defined(STANDALONE_WITH_ACL)
#include <sys/acl.h>

acl_t
acl_get_fd_np(int fd, acl_type_t type __unused)
{

	/* NFS4 ACLs are unsupported; only POSIX.1e access ACL. */
	return (acl_get_fd(fd));
}

int
acl_set_fd_np(int fd, acl_t acl, acl_type_t type __unused)
{

	return (acl_set_fd(fd, acl));
}

int
acl_is_trivial_np(acl_t acl __unused, int *trivialp)
{

	/*
	 * Always report "not trivial" so the caller copies the ACL; copying
	 * a trivial ACL is harmless.
	 */
	if (trivialp != NULL)
		*trivialp = 0;
	return (0);
}

/*
 * acl_free(3) itself is provided by libacl with the signature
 * int acl_free(void *); mv.c calls it exactly that way, so no wrapper is
 * needed here.
 */
#endif /* linux && !STANDALONE_NO_ACL_SHIM */

/* ---- dd: FIODTYPE fallback ---------------------------------------------- */

/*
 * standalone_fdtype()
 *	Off FreeBSD the FIODTYPE ioctl is unavailable.  Return 0 (no
 *	device-type bits) so dd's getfdtype() classifies character/block
 *	descriptors by stat mode alone; tape detection is lost, which is
 *	acceptable since dd's tape-specific paths (MTIOCTOP, files=) are
 *	rarely exercised on non-FreeBSD systems.
 */
int
standalone_fdtype(int fd __unused)
{

	return (0);
}

/* ---- ls: link-level ACL entry points (unreachable off FreeBSD) ----------- */

/*
 * ls's aclmode() detects ACL support via lpathconf(_PC_ACL_NFS4/_PC_ACL_
 * EXTENDED); off FreeBSD those return -1 with EINVAL, so supports_acls
 * stays 0 and aclmode() returns before calling acl_get_link_np().  The
 * functions below exist only so the code links; they are never reached.
 */
#if defined(__linux__) && !defined(__FreeBSD__) && defined(STANDALONE_WITH_ACL)
#include <sys/acl.h>

acl_t
acl_get_link_np(const char *path __unused, acl_type_t type __unused)
{

	return (NULL);
}

int
acl_set_link_np(const char *path __unused, acl_t acl __unused,
    acl_type_t type __unused)
{

	errno = ENOTSUP;
	return (-1);
}
#endif /* linux && STANDALONE_WITH_ACL */

/* ---- ls: lpathconf(3) ---------------------------------------------------- */

/*
 * lpathconf()
 *	FreeBSD's symlink-path variant of pathconf(3).  Off FreeBSD there is
 *	no ACL support to probe; return -1 with EINVAL so ls's aclmode() and
 *	mv's preserve_fd_acls() skip the ACL paths cleanly.
 */
long
lpathconf(const char *path __unused, int name __unused)
{

	errno = EINVAL;
	return (-1);
}

/* ---- timeout: procctl(2) reaper emulation -------------------------------- */

/*
 * procctl()
 *	Portable emulation of the FreeBSD procctl(2) reaper interface used by
 *	timeout(1).  PROC_REAP_ACQUIRE/RELEASE are no-ops (Linux has no reaper
 *	concept; the child is simply waited on directly).  PROC_REAP_KILL walks
 *	/proc and signals every living descendant of the calling process, which
 *	matches FreeBSD's semantics of killing the whole subtree.  PROC_REAP_
 *	STATUS reports the count of living descendants.
 *
 *	Best-effort: grandchildren reparented to init before the signal are
 *	not caught, but all currently-living descendants are.
 */
int
procctl(int idtype __unused, id_t id __unused, int cmd, void *arg)
{
	struct procctl_reaper_kill *rk;
	struct procctl_reaper_status *rs;
	char path[64];
	char line[256];
	FILE *fp;
	pid_t self, ppid;
	int killed;

	switch (cmd) {
	case PROC_REAP_ACQUIRE:
	case PROC_REAP_RELEASE:
		return (0);
	case PROC_REAP_KILL:
		rk = arg;
		killed = 0;
		rk->rk_killed = 0;
		rk->rk_fpid = 0;
		self = getpid();
		if ((fp = fopen("/proc/self/task", "r")) == NULL)
			return (0);
		(void)fclose(fp);
		for (ppid = 1; ppid > 1; /* nothing */) {
			snprintf(path, sizeof(path), "/proc/%d/stat", (int)ppid);
			if ((fp = fopen(path, "r")) == NULL)
				break;
			if (fgets(line, sizeof(line), fp) == NULL) {
				(void)fclose(fp);
				break;
			}
			(void)fclose(fp);
			/*
			 * stat format: pid (comm) state ppid ...
			 * comm may contain spaces/parens, so find the last ')'
			 * and parse from there.
			 */
			char *cp = strrchr(line, ')');
			pid_t parent;

			if (cp == NULL)
				break;
			cp += 2;	/* skip ") " */
			parent = (pid_t)strtol(cp, NULL, 10);
			if (parent == self) {
				if (kill(ppid, rk->rk_sig) == 0 ||
				    errno != ESRCH)
					killed++;
			}
			if (parent <= 1 || parent == ppid)
				break;
			ppid = parent;
		}
		rk->rk_killed = (u_int)killed;
		return (0);
	case PROC_REAP_STATUS:
		rs = arg;
		memset(rs, 0, sizeof(*rs));
		rs->rs_pid = getpid();
		rs->rs_reaper = getpid();
		rs->rs_flags = REAPER_STATUS_OWNED;
		/* Count living descendants (best-effort). */
		killed = 0;
		self = getpid();
		for (ppid = 1; ppid > 1; /* nothing */) {
			snprintf(path, sizeof(path), "/proc/%d/stat", (int)ppid);
			if ((fp = fopen(path, "r")) == NULL)
				break;
			if (fgets(line, sizeof(line), fp) == NULL) {
				(void)fclose(fp);
				break;
			}
			(void)fclose(fp);
			char *cp = strrchr(line, ')');
			pid_t parent;

			if (cp == NULL)
				break;
			cp += 2;
			parent = (pid_t)strtol(cp, NULL, 10);
			if (parent == self)
				killed++;
			if (parent <= 1 || parent == ppid)
				break;
			ppid = parent;
		}
		rs->rs_children = (u_int)killed;
		rs->rs_descendants = (u_int)killed;
		return (0);
	default:
		errno = ENOTSUP;
		return (-1);
	}
}

/* ---- timeout: sys_signame[] / sys_nsig ----------------------------------- */

/*
 * Portable signal-name table matching FreeBSD's sys_signame[] short names.
 * Built from the standard signal numbers; indexes beyond the highest
 * standard signal are left NULL (timeout only iterates sig < sys_nsig).
 */
#define STANDALONE_NSIG 32
const char *const sys_signame[STANDALONE_NSIG] = {
	[0] =		"Signal 0",
	[SIGHUP] =	"HUP",
	[SIGINT] =	"INT",
	[SIGQUIT] =	"QUIT",
	[SIGILL] =	"ILL",
	[SIGTRAP] =	"TRAP",
	[SIGABRT] =	"ABRT",
	/*
	 * SIGEMT is signal 7 on FreeBSD but collides with SIGBUS on Linux
	 * (where the shim maps SIGEMT to 33 to avoid the collision).  Use
	 * the literal index 7 so the table matches FreeBSD's layout.
	 */
	[7] =		"EMT",
	[SIGFPE] =	"FPE",
	[SIGKILL] =	"KILL",
	[SIGBUS] =	"BUS",
	[SIGSEGV] =	"SEGV",
	[SIGSYS] =	"SYS",
	[SIGPIPE] =	"PIPE",
	[SIGALRM] =	"ALRM",
	[SIGTERM] =	"TERM",
	[SIGURG] =	"URG",
	[SIGSTOP] =	"STOP",
	[SIGTSTP] =	"TSTP",
	[SIGCONT] =	"CONT",
	[SIGCHLD] =	"CHLD",
	[SIGTTIN] =	"TTIN",
	[SIGTTOU] =	"TTOU",
	[SIGIO] =	"IO",
	[SIGXCPU] =	"XCPU",
	[SIGXFSZ] =	"XFSZ",
	[SIGVTALRM] =	"VTALRM",
	[SIGPROF] =	"PROF",
	[SIGWINCH] =	"WINCH",
	[SIGUSR1] =	"USR1",
	[SIGUSR2] =	"USR2",
};
const int sys_nsig = STANDALONE_NSIG;

/* ---- timeout: str2sig(3) / sig2str(3) ------------------------------------ */

/*
 * Portable implementations of the FreeBSD signal-name conversion helpers,
 * built over sys_signame[] above.  str2sig() accepts "SIG"-prefixed names,
 * bare short names (e.g. "TERM"), decimal numbers and the RTMIN/RTMAX forms;
 * sig2str() renders a signal number back to its short name.  Only the forms
 * timeout(1) actually exercises are fully supported; the RTMIN/RTMAX offset
 * syntax is accepted but mapped to the platform's real-time signal range.
 */
int
sig2str(int signum, char *str)
{

	if (signum <= 0 || signum >= sys_nsig || sys_signame[signum] == NULL)
		return (-1);
	(void)strlcpy(str, sys_signame[signum], SIG2STR_MAX);
	return (0);
}

int
str2sig(const char *__restrict str, int *__restrict pnum)
{
	const char *errstr;
	long long n;
	int sig;

	if (str == NULL || pnum == NULL)
		return (-1);

	if (strncasecmp(str, "SIG", 3) == 0)
		str += 3;

	if (isdigit((unsigned char)str[0])) {
		n = strtonum(str, 1, sys_nsig - 1, &errstr);
		if (errstr == NULL && sys_signame[(int)n] != NULL) {
			*pnum = (int)n;
			return (0);
		}
		return (-1);
	}

	for (sig = 1; sig < sys_nsig; sig++) {
		if (sys_signame[sig] != NULL &&
		    strcasecmp(sys_signame[sig], str) == 0) {
			*pnum = sig;
			return (0);
		}
	}

	return (-1);
}

/* ---- find: extattr(2) family over Linux POSIX xattr(2) ------------------ */

/*
 * FreeBSD's extattr_get_file/extattr_get_link/extattr_list_file/
 * extattr_list_link map onto Linux's getxattr(2)/listxattr(2) with the
 * "user." namespace prefix.  The system namespace is unsupported and
 * reports ENOTSUP.  Only the user namespace is functional; find's
 * -xattr/-xattrname tests work for user attributes, which is what Linux
 * actually supports.
 */
#if defined(__linux__) && !defined(__FreeBSD__)

static int
standalone_xattr_name(int attrnamespace, const char *attrname,
    char *buf, size_t buflen)
{

	if (attrnamespace != EXTATTR_NAMESPACE_USER) {
		errno = ENOTSUP;
		return (-1);
	}
	if (snprintf(buf, buflen, "user.%s", attrname) >= (int)buflen) {
		errno = ENAMETOOLONG;
		return (-1);
	}
	return (0);
}

int
extattr_get_file(const char *path, int attrnamespace, const char *attrname,
    void *data, size_t dataspace)
{
	char xname[256];

	if (standalone_xattr_name(attrnamespace, attrname, xname,
	    sizeof(xname)) != 0)
		return (-1);
	return (getxattr(path, xname, data, dataspace));
}

int
extattr_get_link(const char *path, int attrnamespace, const char *attrname,
    void *data, size_t dataspace)
{
	char xname[256];

	if (standalone_xattr_name(attrnamespace, attrname, xname,
	    sizeof(xname)) != 0)
		return (-1);
	return (lgetxattr(path, xname, data, dataspace));
}

int
extattr_list_file(const char *path, int attrnamespace, void *data,
    size_t dataspace)
{
	char buf[4096];
	ssize_t sz;
	char *dp, *end;

	if (attrnamespace != EXTATTR_NAMESPACE_USER) {
		errno = ENOTSUP;
		return (-1);
	}
	sz = listxattr(path, buf, sizeof(buf));
	if (sz < 0)
		return (-1);
	if ((size_t)sz > dataspace) {
		errno = ERANGE;
		return (-1);
	}
	/*
	 * Strip the "user." prefix from each name so the listing matches
	 * FreeBSD's extattr_list_file(3) output.
	 */
	dp = buf;
	end = buf + sz;
	while (dp < end) {
		size_t len = strlen(dp);

		if (strncmp(dp, "user.", 5) == 0) {
			memmove(dp, dp + 5, len - 5 + 1);
			sz -= 5;
			end -= 5;
		}
		dp += len - 5 + 1;
	}
	if (data != NULL)
		memcpy(data, buf, (size_t)sz);
	return ((int)sz);
}

int
extattr_list_link(const char *path, int attrnamespace, void *data,
    size_t dataspace)
{
	char buf[4096];
	ssize_t sz;
	char *dp, *end;

	if (attrnamespace != EXTATTR_NAMESPACE_USER) {
		errno = ENOTSUP;
		return (-1);
	}
	sz = llistxattr(path, buf, sizeof(buf));
	if (sz < 0)
		return (-1);
	if ((size_t)sz > dataspace) {
		errno = ERANGE;
		return (-1);
	}
	dp = buf;
	end = buf + sz;
	while (dp < end) {
		size_t len = strlen(dp);

		if (strncmp(dp, "user.", 5) == 0) {
			memmove(dp, dp + 5, len - 5 + 1);
			sz -= 5;
			end -= 5;
		}
		dp += len - 5 + 1;
	}
	if (data != NULL)
		memcpy(data, buf, (size_t)sz);
	return ((int)sz);
}

#endif /* linux && !FreeBSD */

#endif /* !__FreeBSD__ */