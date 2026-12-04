obj-m += led_mod.o
CFLAGS_MODULE := -fno-pic
KDIR := $(HOME)/2627_ESE_SOC_FPGA_TAILLEPIERRE_TAOUIS/emb/linux-socfpga

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
