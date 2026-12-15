# Security Policy

## Supported versions

ext-chardev is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/chardev](https://github.com/php-io-extensions/chardev) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
kernel version (`uname -r`), and the smallest PHP script that shows it. Reports are read
and weighed for the release line in development; before 1.0 there is no response-time commitment.

A defect in a kernel driver belongs with the Linux kernel.

## Security model

ext-chardev passes what PHP gives it to the kernel. It opens nothing: a file descriptor is one the
caller already opened, and the device's own permissions decide who may.

- **Addresses are trusted.** `SpiTransfers::set()`, `I2cMessages::set()` and `I2cMessages::copy()` take
  native addresses as integers. The kernel refuses an unmapped one with `EFAULT`. One that is mapped
  but wrong is read or written as given, and `copy()` reads its address in this process, where a bad
  one ends it. Never take an address from outside the program.
- **Owned buffers are bounded.** A buffer the extension makes always has the length its struct
  states. A second buffer of another length is refused, since the kernel would run past the shorter.
