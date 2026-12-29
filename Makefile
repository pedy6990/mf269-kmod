include $(TOPDIR)/rules.mk
include $(INCLUDE_DIR)/kernel.mk

PKG_NAME:=leds-mf269
PKG_RELEASE:=6
PKG_LICENSE:=GPL-2.0-only
PKG_LICENSE_FILES:=LICENSE

include $(INCLUDE_DIR)/package.mk

define KernelPackage/leds-mf269
  SUBMENU:=LED modules
  TITLE:=ZTE MF269 AW9106B front LEDs
  DEPENDS:=+kmod-i2c-core +kmod-ledtrig-network
  FILES:=$(PKG_BUILD_DIR)/leds-mf269.ko
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/. $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(KERNEL_MAKE) M="$(PKG_BUILD_DIR)" modules
endef

define KernelPackage/leds-mf269/conffiles
/etc/config/mf269-kled
endef

define KernelPackage/leds-mf269/install
	$(INSTALL_DIR) $(1)/etc/init.d $(1)/etc/config $(1)/etc/uci-defaults
	$(INSTALL_BIN) ./files/mf269-kled.init $(1)/etc/init.d/mf269-kled
	$(INSTALL_CONF) ./files/mf269-kled.config $(1)/etc/config/mf269-kled
	$(INSTALL_BIN) ./files/mf269-triggers $(1)/etc/uci-defaults/99-mf269-triggers
	$(INSTALL_DIR) $(1)/etc/hotplug.d/ntp
	$(INSTALL_DATA) ./files/mf269-ntp $(1)/etc/hotplug.d/ntp/99-mf269
endef

define KernelPackage/leds-mf269/postinst
#!/bin/sh
[ -n "$${IPKG_INSTROOT}" ] && exit 0
# release GPIO54 and the LED names held by the old userspace package
for s in mf269-uleds mf269-gpio54; do
	[ -x /etc/init.d/$$s ] || continue
	/etc/init.d/$$s stop
	/etc/init.d/$$s disable
done
/etc/init.d/mf269-kled enable
/etc/init.d/mf269-kled restart
exit 0
endef

$(eval $(call KernelPackage,leds-mf269))
