// SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause
/*
 * Build wrapper for the kernel's LZ4 decompressor object.
 *
 * The decompressor implementation lives in lz4_decompress.c because the
 * pre-boot decompressor includes that file directly.  Keeping the kernel
 * build behind this wrapper lets lz4_decompress.o be a composite object when
 * the ARM64 NEON decoder is built in, without clashing with the source name.
 */
#include "lz4_decompress.c"
