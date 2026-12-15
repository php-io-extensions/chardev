---
type: Architecture
title: Buffers
description: SpiTransfers and I2cMessages: owned buffers, trusted addresses, length rules.
resource: src/spidev.c
tags: [chardev, memory, ownership]
status: draft
generated: { by: claude-opus/5.5, at: 2026-12-14T22:40:00-05:00 }
sources:
  - id: src
    resource: src/spidev.c
    title: src/spidev.c
---

# Overview

`SpiTransfers` holds an array of `struct spi_ioc_transfer`, `I2cMessages` one of `struct i2c_msg`. Both are final, not cloneable, not serializable.[^src]

- `set()` writes a whole struct and frees any buffer the object had made for that index. Addresses in it are the caller's.
- `bytes()` and `reads()` make a buffer the object owns and set the struct's pointer and length. Owned memory is request memory: it is freed by `set()`, by a replacement, or with the object.
- An SPI transfer has one `len` for both directions. When the other direction's pointer is set, the new buffer has to be exactly `len` bytes, or the kernel would run past the shorter one.
- `I2cMessages::copy()` grows the owned buffer. Its offset may not pass the bytes already held, so a message has no unwritten gap, and it stops at 65,535 bytes, the limit of `len`.
- `reads()` on a message does not set `I2C_M_RD`; flags are `set()`'s.

[^src]: spidev source; i2cdev.c follows the same shape
