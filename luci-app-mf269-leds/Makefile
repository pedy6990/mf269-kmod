include $(TOPDIR)/rules.mk

PKG_NAME:=luci-app-mf269-leds
PKG_VERSION:=1.0.0
PKG_RELEASE:=3
PKG_LICENSE:=GPL-2.0-only

include $(INCLUDE_DIR)/package.mk

define Package/luci-app-mf269-leds
  SECTION:=luci
  CATEGORY:=LuCI
  SUBMENU:=3. Applications
  TITLE:=MF269 LED brightness field in LED Configuration
  PKGARCH:=all
  EXTRA_DEPENDS:=luci-base
endef

define Build/Compile
endef

define Package/luci-app-mf269-leds/install
	$(INSTALL_DIR) $(1)/www/luci-static/resources/view/system/led-trigger $(1)/usr/share/ucitrack
	$(INSTALL_DATA) ./files/mf269-brightness.js $(1)/www/luci-static/resources/view/system/led-trigger/mf269-brightness.js
	$(INSTALL_DATA) ./files/ucitrack.json $(1)/usr/share/ucitrack/luci-app-mf269-leds.json
endef

define Package/luci-app-mf269-leds/postinst
#!/bin/sh
[ -n "$${IPKG_INSTROOT}" ] && exit 0
rm -rf /tmp/luci-indexcache* /tmp/luci-modulecache
/etc/init.d/rpcd reload
/etc/init.d/ucitrack restart
exit 0
endef

$(eval $(call BuildPackage,luci-app-mf269-leds))
