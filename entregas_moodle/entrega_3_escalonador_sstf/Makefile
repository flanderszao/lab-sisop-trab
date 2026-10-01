# Makefile - Escalonador de Disco SSTF
# Laboratorio de Sistemas Operacionais - PUCRS

obj-m := sstf-iosched.o

BUILDROOT_DIR ?= $(PWD)/../../buildroot
KDIR ?= $(BUILDROOT_DIR)/output/build/linux-custom
COMPILER ?= $(BUILDROOT_DIR)/output/host/bin/i686-buildroot-linux-uclibc-gcc

all:
	@if [ -d "$(KDIR)" ]; then \
		$(MAKE) -C $(KDIR) M=$(PWD) modules; \
	else \
		echo "KDIR nao encontrado. Se compilado como builtin, veja kernel_sstf.patch"; \
	fi
	@if [ -x "$(COMPILER)" ]; then \
		$(COMPILER) -o sector_read sector_read.c; \
	else \
		gcc -o sector_read sector_read.c; \
	fi

clean:
	rm -f *.o *.ko .*.cmd
	rm -f modules.order Module.symvers
	rm -f sstf-iosched.mod.c sstf-iosched.mod.o
	rm -f sector_read
