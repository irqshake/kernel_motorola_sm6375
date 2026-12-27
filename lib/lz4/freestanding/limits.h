/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 * Author: Michal Wilczynski <m.wilczynski@samsung.com>
 *
 * Freestanding <limits.h> for the vendored upstream LZ4 sources; lz4.c needs
 * UINT_MAX and lz4hc.c needs INT_MAX.
 */
#ifndef __LZ4_FREESTANDING_LIMITS_H__
#define __LZ4_FREESTANDING_LIMITS_H__

#include <linux/limits.h>

/*
 * lz4.c builds as C89 under the kernel's -std=gnu89 and checks UINT_MAX
 * against 4294967295UL with #if.  <vdso/limits.h> spells UINT_MAX as
 * (~0U), which the preprocessor evaluates at uintmax_t width, so on
 * 64-bit targets the check misfires.  Give the preprocessor the literal
 * upstream expects.
 */
#undef UINT_MAX
#define UINT_MAX 4294967295UL

#endif
