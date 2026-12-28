// SPDX-License-Identifier: GPL-2.0-only
/*
 * Private wrapper for the ARM64 LZ4 NEON prefix decoder.
 *
 * The assembly implementation is derived from the Android/Samsung lz4armv8
 * NEON decompressor (commit 0ac937ecd2c0d83f65c7b9250e454bb1eb307697).
 */
#include <asm/cputype.h>
#include <asm/neon.h>
#include <linux/compiler.h>
#include <linux/linkage.h>
#include <linux/lz4.h>
#include <linux/types.h>

#include "../lz4_neon.h"

asmlinkage int _lz4_decompress_asm(u8 **dst_ptr, u8 *dst_begin,
				   u8 *dst_end, const u8 **src_ptr,
				   const u8 *src_end, bool dip);
asmlinkage int _lz4_decompress_asm_noprfm(u8 **dst_ptr, u8 *dst_begin,
					  u8 *dst_end,
					  const u8 **src_ptr,
					  const u8 *src_end, bool dip);

/*
 * Called only by the safe full-block decoder after its SIMD eligibility,
 * size and overlap checks.  The 128-byte tail reserve bounds the assembly's
 * deliberate vector overreads and overwrites; the generic decoder handles
 * the remainder as a suffix against the already decoded prefix.
 */
noinline int lz4_decompress_neon(const char *src, char *dst, int src_size,
				 int dst_capacity)
{
	const u8 *ip = (const u8 *)src;
	const u8 *iend = ip + src_size;
	const u8 *fast_iend = iend - LZ4_FAST_MARGIN;
	u8 *op = (u8 *)dst;
	u8 *oend = op + dst_capacity;
	u8 *fast_oend = oend - LZ4_FAST_MARGIN;
	int ret;

	kernel_neon_begin();
	switch (read_cpuid_part_number()) {
	case ARM_CPU_PART_CORTEX_A53:
		ret = _lz4_decompress_asm_noprfm(&op, (u8 *)dst, fast_oend,
						 &ip, fast_iend, false);
		break;
	default:
		ret = _lz4_decompress_asm(&op, (u8 *)dst, fast_oend, &ip,
					  fast_iend, false);
		break;
	}
	kernel_neon_end();

	/*
	 * Restart from the original buffers if the prefix decoder failed.
	 * The zero-dictionary path forwards to upstream's renamed generic
	 * decoder, not back to the accelerated public entry point.
	 */
	if (ret < 0)
		return LZ4_decompress_safe_usingDict(src, dst, src_size,
						     dst_capacity, NULL, 0);

	/*
	 * Decode the unprocessed tail from a sequence boundary, using the
	 * already produced output as a contiguous prefix dictionary.
	 */
	ret = LZ4_decompress_safe_usingDict((const char *)ip, (char *)op,
					    (int)(iend - ip),
					    (int)(oend - op),
					    dst, (int)(op - (u8 *)dst));
	if (ret < 0)
		return ret;
	return (int)(op - (u8 *)dst) + ret;
}
