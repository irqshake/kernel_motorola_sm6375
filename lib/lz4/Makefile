# SPDX-License-Identifier: GPL-2.0-only
ccflags-y += -O3

# upstream/ holds the upstream LZ4 sources lz4_deps.h describes; replace them
# with a later release rather than patch them further.  The three entry point
# files include them.  freestanding/ supplies the ISO C headers upstream
# includes that -nostdinc does not provide.
ccflags-y += -I $(srctree)/$(src)/freestanding

obj-$(CONFIG_LZ4_COMPRESS)	+= lz4_compress.o
obj-$(CONFIG_LZ4HC_COMPRESS)	+= lz4hc_compress.o
obj-$(CONFIG_LZ4_DECOMPRESS)	+= lz4_decompress.o
lz4_decompress-y := lz4_decompress_kernel.o
ifeq ($(CONFIG_ARM64)$(CONFIG_KERNEL_MODE_NEON),yy)
lz4_decompress-y += lz4armv8/lz4accel.o lz4armv8/lz4armv8.o
endif

# lz4hc.c pulls in lz4.c's common definitions, which include two decoder
# tables nothing here uses when LZ4_FAST_DEC_LOOP is off.
CFLAGS_lz4hc_compress.o += $(call cc-disable-warning, unused-const-variable)
