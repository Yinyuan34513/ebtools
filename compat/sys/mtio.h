/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Compatibility shim for <sys/mtio.h> on non-FreeBSD systems.
 *
 * Mirrors the FreeBSD base system's <sys/sys/mtio.h> definitions used by
 * bin/pax (struct mtop / struct mtget and the MTIOCTOP / MTIOCGET ioctls).
 * On FreeBSD itself the real system header is used instead.
 */

#ifndef _STANDALONE_COMPAT_SYS_MTIO_H_
#define _STANDALONE_COMPAT_SYS_MTIO_H_

#include <sys/types.h>
#include <sys/ioctl.h>

/* structure for MTIOCTOP - mag tape op command */
struct mtop {
	short	mt_op;		/* operations defined below */
	int32_t	mt_count;	/* how many of the them */
};

/* operations */
#define MTWEOF		0	/* write an end-of-file record */
#define MTFSF		1	/* forward space file */
#define MTBSF		2	/* backward space file */
#define MTFSR		3	/* forward space record */
#define MTBSR		4	/* backward space record */
#define MTREW		5	/* rewind */
#define MTOFFL		6	/* rewind and put the drive offline */
#define MTNOP		7	/* no operation, sets status only */
#define MTCACHE		8	/* enable controller cache */
#define MTNOCACHE	9	/* disable controller cache */

/* structure for MTIOCGET - mag tape get status command */
struct mtget {
	short	mt_type;	/* type of magtape device */
	short	mt_dsreg;	/* ``drive status'' register */
	short	mt_erreg;	/* ``error'' register */
	short	mt_resid;	/* residual count */
	int32_t	mt_fileno;	/* relative file number of current position */
	int32_t	mt_blkno;	/* relative block number of current position */
};

#define	MTIOCTOP	_IOW('m', 1, struct mtop)	/* do a mag tape op */
#define	MTIOCGET	_IOR('m', 2, struct mtget)	/* get tape status */

#endif /* !_STANDALONE_COMPAT_SYS_MTIO_H_ */