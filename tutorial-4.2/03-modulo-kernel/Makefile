obj-m += mem_exp.o

ROOT_DIR := $(abspath $(CURDIR)/../..)
KDIR := $(ROOT_DIR)/buildroot/output/build/linux-custom
CROSS_COMPILE := $(ROOT_DIR)/buildroot/output/host/bin/i686-buildroot-linux-uclibc-
ARCH := i386

.PHONY: all clean

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
