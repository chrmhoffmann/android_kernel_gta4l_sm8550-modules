# SPDX-License-Identifier: GPL-2.0-only

KBUILD_OPTIONS += AUDIO_ROOT=$(KERNEL_SRC)/$(M) MODNAME=audio CONFIG_ARCH_BENGAL=y

all: modules

modules modules_install clean:
	$(MAKE) INSTALL_MOD_STRIP=1 -C $(KERNEL_SRC) M=$(M) $@ $(KBUILD_OPTIONS)
