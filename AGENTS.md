# Agent guidance — php-io-extensions/chardev

1. **Read [`.okf/index.md`](.okf/index.md) first** before changing the API, the C, or packaging. Open only the concepts the change touches.
2. **Kernel requests, 1:1.** One PHP function is one ioctl request from a character device's header, under its C name, in the `Chardev` namespace. Only devices with no C library belong here: GPIO lines go through libgpiod and displays through libdrm, in their own extensions. No composites, no event loop, no opening of devices.
3. **Failure is -1**, with the errno kept for `Chardev\errno()`. The kernel's refusals pass through. A `ValueError` is only for a value that does not fit its C type, or one that would make the kernel or a copy run past a buffer this extension owns.
4. **Glue** is `SpiTransfers` and `I2cMessages`, the two structs that hold pointers, with the methods `set`, `bytes`, `reads`, `received` and `copy`. `glue`, `helpers` and `sites` in `bindings.json` are Angel's to edit.
5. **Addresses are trusted**; owned buffers are bounded. See [`.okf/architecture/buffers.md`](.okf/architecture/buffers.md).
6. **The stub is the declaration.** Edit `stubs/*.stub.php`, regenerate with `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`, commit both. Never hand-edit `*_arginfo.h`. One `src/<group>.c` per stub.
7. **Constants come from the headers** through `@cvalue`. One that an older header lacks sits inside `#ifdef`.
8. **Build** on Linux: `bash install-debian-trixie.sh`. A Mac cannot compile this extension. No warnings from `src/`, on NTS and ZTS.
9. **Tests are Pest v5.** A test that drives a bus runs only on the device an environment variable names, since anything may be wired to it. Nothing in the suite blanks or pans a display.
10. **Durable facts go in `.okf`.** Update the concept, bump its `generated.at`, append `.okf/log.md`.
11. **Version** is `PHP_CHARDEV_VERSION` in `php_chardev.h`: 0.12.0. It moves with `composer.json`, and only past a published tag.
