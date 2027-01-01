# SPDX-License-Identifier: GPL-2.0-only
PGO_PROFILE	:= n
ccflags-y	+= -DPGO_DEBUGFS

debugfs-objs	:= inode.o file.o

ifeq ($(CONFIG_DEBUG_FS),y)
obj-y += debugfs.o
else ifeq ($(CONFIG_PGO_CLANG),y)
obj-y += debugfs.o
endif

