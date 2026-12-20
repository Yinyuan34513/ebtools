/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Compatibility shim for <sys/procctl.h> on non-FreeBSD systems.
 *
 * Mirrors the FreeBSD base system's procctl(2) reaper interface used by
 * bin/timeout (PROC_REAP_* commands, struct procctl_reaper_status /
 * struct procctl_reaper_kill, and the procctl() prototype).  The actual
 * implementation lives in compat/freebsd_stubs.c and provides a portable
 * /proc-based reaper emulation.  On FreeBSD itself the real system header
 * is used instead.
 */

#ifndef _STANDALONE_COMPAT_SYS_PROCCTL_H_
#define _STANDALONE_COMPAT_SYS_PROCCTL_H_

#include <sys/types.h>
#include <sys/wait.h>

/*
 * FreeBSD's idtype_t values used by procctl.  glibc defines P_ALL/P_PID/
 * P_PGID as macros (linux/wait.h) and an idtype_t enum (bits/types/
 * idtype_t.h); only define what is missing.
 */
#ifndef P_ALL
#define P_ALL 0
#endif
#ifndef P_PID
#define P_PID 1
#endif

/* procctl(2) reaper commands (sys/sys/procctl.h). */
#ifndef PROC_REAP_ACQUIRE
#define PROC_REAP_ACQUIRE 2	/* reaping enable */
#endif
#ifndef PROC_REAP_RELEASE
#define PROC_REAP_RELEASE 3	/* reaping disable */
#endif
#ifndef PROC_REAP_STATUS
#define PROC_REAP_STATUS 4	/* reaping status */
#endif
#ifndef PROC_REAP_GETPIDS
#define PROC_REAP_GETPIDS 5	/* get descendants */
#endif
#ifndef PROC_REAP_KILL
#define PROC_REAP_KILL 6	/* kill descendants */
#endif

/* Result of PROC_REAP_STATUS (returned by value). */
struct procctl_reaper_status {
	u_int	rs_flags;
	u_int	rs_children;
	u_int	rs_descendants;
	pid_t	rs_reaper;
	pid_t	rs_pid;
	u_int	rs_pad0[15];
};

/* struct procctl_reaper_status rs_flags */
#define REAPER_STATUS_OWNED	0x00000001
#define REAPER_STATUS_REALINIT	0x00000002

struct procctl_reaper_pidinfo {
	pid_t	pi_pid;
	pid_t	pi_subtree;
	u_int	pi_flags;
	u_int	pi_pad0[15];
};

#define REAPER_PIDINFO_VALID	0x00000001
#define REAPER_PIDINFO_CHILD	0x00000002
#define REAPER_PIDINFO_REAPER	0x00000004
#define REAPER_PIDINFO_ZOMBIE	0x00000008
#define REAPER_PIDINFO_STOPPED	0x00000010
#define REAPER_PIDINFO_EXITING	0x00000020

struct procctl_reaper_pids {
	u_int	rp_count;
	u_int	rp_pad0[15];
	struct procctl_reaper_pidinfo *rp_pids;
};

struct procctl_reaper_kill {
	int	rk_sig;		/* in  - signal to send */
	u_int	rk_flags;	/* in  - REAPER_KILL flags */
	pid_t	rk_subtree;	/* in  - subtree, if REAPER_KILL_SUBTREE */
	u_int	rk_killed;	/* out - count of processes successfully
				   killed */
	pid_t	rk_fpid;	/* out - first failed pid for which error
				   is returned */
	u_int	rk_pad0[15];
};

#define REAPER_KILL_CHILDREN	0x00000001
#define REAPER_KILL_SUBTREE	0x00000002

#ifndef _STANDALONE_PROCCTL_DECLARED
#define _STANDALONE_PROCCTL_DECLARED
int procctl(int idtype, id_t id, int cmd, void *arg);
#endif

#endif /* !_STANDALONE_COMPAT_SYS_PROCCTL_H_ */