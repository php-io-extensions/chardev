<div align="center" id="header">

<h1>ext-chardev</h1>

<h3>SPI, I2C, framebuffer and DMA buffer requests of the Linux kernel, in PHP 8.4+</h3>

[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/chardev/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/chardev/actions/workflows/ci.yml)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/chardev?style=flat-square)](https://packagist.org/packages/php-io-extensions/chardev)
[![License](https://img.shields.io/github/license/php-io-extensions/chardev?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux-blue?style=flat-square&logo=linux&logoColor=white)](#requirements)

</div>

On Linux an SPI bus, an I2C bus and a framebuffer are files: `/dev/spidev0.0`, `/dev/i2c-1`, `/dev/fb0`. You open one, then ask the kernel for things with `ioctl()`, and each request takes a small C struct. No library sits over these, only the kernel's headers.

<b>The only problem?</b> Those structs hold memory addresses, which plain PHP cannot give them. This extension binds the requests one to one under their C names, with two classes that hold the structs. Bytes can come from a PHP string or straight from memory, so a picture can go from a painter to a panel without passing through PHP.

| Device | Requests |
|---|---|
| spidev | `SPI_IOC_MESSAGE`, and reading and writing mode, bit order, word size and clock |
| i2c-dev | `I2C_RDWR`, `I2C_SMBUS`, `I2C_FUNCS`, `I2C_SLAVE` and the other settings |
| fbdev | size and layout, panning, blanking, vertical sync |
| dma-heap, dma-buf | allocate a buffer devices can share, and bracket access to it |

[SUPPORT.md](SUPPORT.md) lists every request in those headers and whether it is bound.

## Basic usage

The extension opens nothing. These examples use [ext-posi](https://github.com/php-io-extensions/posi) for that.

Send a command byte and then pixels from memory, as one SPI message:

```php
$fd = posix_open('/dev/spidev0.0', O_RDWR | O_CLOEXEC);

$transfers = new Chardev\SpiTransfers(2);

// tx_buf, rx_buf, len, speed_hz, delay_usecs, bits_per_word, cs_change, tx_nbits, rx_nbits, word_delay_usecs
$transfers->set(0, 0, 0, 0, 10_000_000, 0, 8, 0, 0, 0, 0);
$transfers->bytes(0, "\x2C");
$transfers->set(1, $address, 0, $length, 10_000_000, 0, 8, 0, 0, 0, 0);

if (Chardev\SPI_IOC_MESSAGE($fd, $transfers) === -1) {
    echo posix_strerror(Chardev\errno()), "\n";
}
```

Read six bytes from an I2C chip's register, with a repeated START between the write and the read:

```php
$fd = posix_open('/dev/i2c-1', O_RDWR | O_CLOEXEC);

$messages = new Chardev\I2cMessages(2);
$messages->set(0, 0x53, 0, 0, 0);
$messages->bytes(0, "\x32");
$messages->set(1, 0x53, Chardev\I2C_M_RD, 0, 0);
$messages->reads(1, 6);

Chardev\I2C_RDWR($fd, $messages);
['x' => $x, 'y' => $y, 'z' => $z] = unpack('vx/vy/vz', $messages->received(1));
```

`set()` writes a whole struct, so call it before `bytes()`, `reads()` or `copy()`.

## Requirements

| | |
|---|---|
| OS | Linux |
| PHP | 8.4 or newer, NTS or ZTS |
| Headers | `linux-libc-dev`. There is no library to link. |

Your user needs access to the device: usually the `spi`, `i2c` or `video` group.

## Installation

With [PIE](https://github.com/php/pie):

```bash
pie install php-io-extensions/chardev
```

From a checkout:

```bash
sudo apt install build-essential linux-libc-dev php8.4-dev
bash install-debian-trixie.sh
```

Check it with `php --ri chardev`.

## API

Names are the C names, in the `Chardev` namespace; [`stubs/`](stubs) declares them all. A request answers what `ioctl()` answers: -1 when the kernel refused, with the reason in `Chardev\errno()`.

| Method | On | Does |
|---|---|---|
| `set(index, …)` | both | writes one struct, its fields in C order; addresses are integers |
| `bytes(index, string)` | both | sends this string |
| `reads(index, length)` | both | makes a buffer to read into |
| `received(index)` | both | the bytes in that buffer, or null |
| `copy(index, offset, address, length)` | `I2cMessages` | puts memory after a lead byte, since an I2C message is one buffer |

Addresses are trusted: each must stay valid until the request returns.

## Testing

```bash
composer install
php -d memory_limit=128M vendor/bin/pest --ci
```

Bus tests run only on a device you name: `CHARDEV_SPI=/dev/spidev0.1` (it uses the controller's own loopback) and `CHARDEV_I2C=/dev/i2c-1,0x3c,0x50` (the bus, a chip that answers, an address that does not).
