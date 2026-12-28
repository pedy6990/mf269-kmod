# kmod-leds-mf269

Kernel LED driver for the AW9106B front LEDs of the ZTE MF269.

**Status: not yet compiled or tested on hardware.** Register values come from
the userspace package MF269-LED-Controller 1.0.0-r3.

Target: OpenWrt 25.12.7, qualcommax/ipq807x, kernel 6.12.122.

## Behaviour
| LED | Device | Mode |
|---|---|---|
| blue network | wan | link |
| orange network | wan | tx/rx |
| blue wifi | br-lan | link |
| orange wifi | br-lan | tx/rx |

br-lan includes wired LAN, so the wifi LEDs also react to wired traffic.
Installing replaces any existing `system` LED entries for these four LEDs.

## Build
GitHub Actions builds the package on every push. Manually, inside the SDK:

    REPO_DIR=/path/to/mf269-kmod
    mkdir -p package/kmod-leds-mf269
    cp -r "$REPO_DIR/Makefile" "$REPO_DIR/LICENSE" "$REPO_DIR/src" "$REPO_DIR/files" package/kmod-leds-mf269/
    ./scripts/feeds update -a
    ./scripts/feeds install gpiod-tools
    echo CONFIG_PACKAGE_kmod-leds-mf269=m >> .config
    make defconfig
    make package/kmod-leds-mf269/compile V=s

## Install
    apk update
    apk add --allow-untrusted ./kmod-leds-mf269*.apk

The service is enabled and started automatically, and old
mf269-uleds / mf269-gpio54 services are stopped and disabled.

## Brightness (0..255)
    uci set mf269-kled.main.wifi_orange=60
    uci commit mf269-kled
    service mf269-kled restart

## License
GPL-2.0-only, see LICENSE.
