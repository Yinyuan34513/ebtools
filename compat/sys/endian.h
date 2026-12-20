/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Compatibility shim for <sys/endian.h> on non-FreeBSD systems.
 *
 * FreeBSD provides the byte-swap macros (htobe32, be32toh, htobe64, ...) in
 * <sys/endian.h>; glibc provides the same in <endian.h>.  fortune/strfile/
 * unstr include <sys/endian.h>; forward to glibc's <endian.h>.  On FreeBSD
 * itself the real system header is used instead.
 */

#ifndef _STANDALONE_COMPAT_SYS_ENDIAN_H_
#define _STANDALONE_COMPAT_SYS_ENDIAN_H_

#include <stdint.h>
#include_next <endian.h>

#endif /* !_STANDALONE_COMPAT_SYS_ENDIAN_H_ */