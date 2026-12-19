# Log

## 2026-12-18

* **PHP 8.6**: the object offset is taken with C's `offsetof`. PHP 8.6 removed the `XtOffsetOf` macro, so `src/` did not compile there.
* **32-bit PHP**: every `__u32` argument and 4-byte struct field was refused on `armhf` ("must be between 0 and -1"), because the bound was `(zend_long) UINT32_MAX`, which is -1 where `zend_long` is 32 bits. `phpcd_u32()` and the field writer in `src/runtime.c` take the value by its bits there, as ext-drm does; on a 64-bit PHP the checks are unchanged. The range test asserts the refusal on 64-bit and the kernel's answer on 32-bit.
* **Version**: 0.12.0 in `composer.json` and `PHP_CHARDEV_VERSION` (`php_chardev.h`); `branch-alias` `dev-main` is `0.12.x-dev`. No API or behaviour change in this step.
* **Tests**: Pest v5, since Pest v4 does not install on PHP 8.6.
* **CI**: builds and tests PHP 8.6 beside 8.4 and 8.5; `.github/workflows/apt.yml` asks `php-io-extensions/apt` to build and publish a pushed `v*` tag.

## 2026-12-14

* Bundle created with ext-chardev 0.11.0: 27 of the 47 requests in spidev, i2c-dev, fb, dma-heap and dma-buf's headers. [requests](api/requests.md), [buffers](architecture/buffers.md), [build](runbooks/build.md).
* Built without a warning from `src/` on PHP 8.4: Pi 5 (kernel 6.18) ZTS and NTS, x86_64 Ubuntu 24.04 ZTS, Jetson Orin (Jetson Linux R39) ZTS.
* Pi 5, both builds: 38 passed with the buses named. SPI ran in the RP1 controller's loopback on `spidev0.1`, a string and a 300-byte span in one message; I2C read an SSD1306's status byte at 0x3C and got `EREMOTEIO` at 0x50. x86_64: 34 passed, 4 skipped. Jetson: 33 passed, 5 skipped.
* `SPI_MOSI_IDLE_HIGH` is in the Pi's headers and not in Ubuntu 24.04's; it and the other newer mode bits sit inside `#ifdef`.
* **Checks**: every range check goes through `phpcd_range`, with a unit for lengths. `I2C_SMBUS` takes its data by PHP's own `?string` parsing. `fb_var_screeninfo` has no constructor: a new object is made zeroed with its four bitfields.
* Rebuilt and rerun after that: Pi 5 ZTS and NTS 40 passed with the buses named; x86_64 NTS and ZTS 38 passed, 2 skipped (run as root); Jetson 35 passed, 5 skipped.
