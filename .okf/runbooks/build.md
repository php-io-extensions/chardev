---
type: Runbook
title: Build, install, test
description: Install script, suite, and the two variables that let bus tests run.
resource: install-debian-trixie.sh
tags: [chardev, build, linux]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:40:00-05:00 }
sources:
  - id: src
    resource: install-debian-trixie.sh
    title: install-debian-trixie.sh
---

# Overview

`bash install-debian-trixie.sh` builds for the `php` on `PATH`, fails on a warning from `src/`, installs and enables the module.[^src]

`composer install`, then `php -d memory_limit=128M vendor/bin/pest --ci`. Framebuffer and heap tests skip without the device. Bus tests skip unless named:

- `CHARDEV_SPI=/dev/spidev0.1`: switches the controller to `SPI_LOOP`, sends, and restores the mode. Pick a chip select with nothing on it.
- `CHARDEV_I2C=/dev/i2c-1,0x3c,0x50`: the bus, a chip that answers a one-byte read, and an address where none does.

Tests that point at native memory need ext-posi.

[^src]: installer
