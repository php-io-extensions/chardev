---
type: API
title: Requests
description: Requests bound per header, return values, by-ref outputs and value structs.
resource: stubs/
tags: [chardev, ioctl, api]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:40:00-05:00 }
sources:
  - id: src
    resource: stubs/
    title: stubs/
---

# Overview

One function per request, in namespace `Chardev`, named for the request. `scripts/support.php` writes [SUPPORT.md](../../SUPPORT.md) from the installed headers.[^src]

- **Result**: `ioctl()`'s own. -1 is a refusal; `Chardev\errno()` answers its errno until the next refusal, and starts each PHP request at 0.
- **Readers** (`SPI_IOC_RD_*`, `I2C_FUNCS`) assign their by-ref argument only when the kernel answered.
- **`I2C_SMBUS`** takes `union i2c_smbus_data` as a string of up to 34 bytes and writes 34 back. Null passes a NULL pointer, for transactions without data.
- **Value structs** (`fb_var_screeninfo`, `fb_fix_screeninfo`, `fb_bitfield`, `dma_heap_allocation_data`) are objects filled in place. `reserved` fields are not exposed and go in as 0.
- **`SPI_IOC_MESSAGE`** works out the request number from the object's count; the header's encoding tops out at 511 transfers.

[^src]: stubs
