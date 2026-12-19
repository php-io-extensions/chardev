<?php

declare(strict_types=1);

use Chardev as C;

it('answers -1 and keeps the errno when the descriptor is not that device', function (Closure $request): void {
    [$stream, $fd] = openFd('/dev/null');

    expect($request($fd))->toBe(-1)
        ->and(C\errno())->toBe(25) // ENOTTY
        ->and($request(-1))->toBe(-1)
        ->and(C\errno())->toBe(9); // EBADF
    fclose($stream);
})->with([
    'SPI_IOC_MESSAGE' => fn (int $fd) => C\SPI_IOC_MESSAGE($fd, new C\SpiTransfers(1)),
    'SPI_IOC_RD_MODE' => fn (int $fd) => C\SPI_IOC_RD_MODE($fd, $value),
    'SPI_IOC_WR_MODE' => fn (int $fd) => C\SPI_IOC_WR_MODE($fd, 0),
    'SPI_IOC_RD_LSB_FIRST' => fn (int $fd) => C\SPI_IOC_RD_LSB_FIRST($fd, $value),
    'SPI_IOC_WR_LSB_FIRST' => fn (int $fd) => C\SPI_IOC_WR_LSB_FIRST($fd, 0),
    'SPI_IOC_RD_BITS_PER_WORD' => fn (int $fd) => C\SPI_IOC_RD_BITS_PER_WORD($fd, $value),
    'SPI_IOC_WR_BITS_PER_WORD' => fn (int $fd) => C\SPI_IOC_WR_BITS_PER_WORD($fd, 8),
    'SPI_IOC_RD_MAX_SPEED_HZ' => fn (int $fd) => C\SPI_IOC_RD_MAX_SPEED_HZ($fd, $value),
    'SPI_IOC_WR_MAX_SPEED_HZ' => fn (int $fd) => C\SPI_IOC_WR_MAX_SPEED_HZ($fd, 1_000_000),
    'SPI_IOC_RD_MODE32' => fn (int $fd) => C\SPI_IOC_RD_MODE32($fd, $value),
    'SPI_IOC_WR_MODE32' => fn (int $fd) => C\SPI_IOC_WR_MODE32($fd, 0),
    'I2C_RETRIES' => fn (int $fd) => C\I2C_RETRIES($fd, 1),
    'I2C_TIMEOUT' => fn (int $fd) => C\I2C_TIMEOUT($fd, 1),
    'I2C_SLAVE' => fn (int $fd) => C\I2C_SLAVE($fd, 0x3C),
    'I2C_SLAVE_FORCE' => fn (int $fd) => C\I2C_SLAVE_FORCE($fd, 0x3C),
    'I2C_TENBIT' => fn (int $fd) => C\I2C_TENBIT($fd, 0),
    'I2C_FUNCS' => fn (int $fd) => C\I2C_FUNCS($fd, $value),
    'I2C_RDWR' => fn (int $fd) => C\I2C_RDWR($fd, new C\I2cMessages(1)),
    'I2C_PEC' => fn (int $fd) => C\I2C_PEC($fd, 0),
    'I2C_SMBUS' => fn (int $fd) => C\I2C_SMBUS($fd, C\I2C_SMBUS_READ, 0, C\I2C_SMBUS_BYTE, $data),
    'FBIOGET_VSCREENINFO' => fn (int $fd) => C\FBIOGET_VSCREENINFO($fd, new C\fb_var_screeninfo),
    'FBIOGET_FSCREENINFO' => fn (int $fd) => C\FBIOGET_FSCREENINFO($fd, new C\fb_fix_screeninfo),
    'FBIOPAN_DISPLAY' => fn (int $fd) => C\FBIOPAN_DISPLAY($fd, new C\fb_var_screeninfo),
    'FBIOBLANK' => fn (int $fd) => C\FBIOBLANK($fd, C\FB_BLANK_UNBLANK),
    'FBIO_WAITFORVSYNC' => fn (int $fd) => C\FBIO_WAITFORVSYNC($fd, 0),
    'DMA_HEAP_IOCTL_ALLOC' => fn (int $fd) => C\DMA_HEAP_IOCTL_ALLOC($fd, new C\dma_heap_allocation_data),
    'DMA_BUF_IOCTL_SYNC' => fn (int $fd) => C\DMA_BUF_IOCTL_SYNC($fd, C\DMA_BUF_SYNC_START),
]);

it('refuses a value that does not fit the C type', function (): void {
    expect(fn () => C\SPI_IOC_WR_MODE(0, 256))->toThrow(ValueError::class, 'Argument #2 ($value) must be between 0 and 255');

    if (PHP_INT_SIZE > 4) {
        expect(fn () => C\SPI_IOC_WR_MAX_SPEED_HZ(0, 2 ** 32))->toThrow(ValueError::class, 'must be between 0 and 4294967295')
            ->and(fn () => C\I2C_FUNCS(2 ** 40, $funcs))->toThrow(ValueError::class, 'Argument #1 ($fd)');

        return;
    }

    // A 32-bit PHP int is a C int and holds a __u32 by its bits, so both calls reach the kernel,
    // which has no such descriptor.
    expect(C\SPI_IOC_WR_MAX_SPEED_HZ(-1, -1))->toBe(-1)
        ->and(C\errno())->toBe(9) // EBADF
        ->and(C\I2C_FUNCS(PHP_INT_MAX, $funcs))->toBe(-1)
        ->and(C\errno())->toBe(9);
});

it('takes a string or null as SMBus data, no longer than the union', function (): void {
    $long = str_repeat('x', C\I2C_SMBUS_BLOCK_MAX + 3);
    $list = [];

    expect(fn () => C\I2C_SMBUS(0, C\I2C_SMBUS_WRITE, 0, C\I2C_SMBUS_BYTE_DATA, $long))->toThrow(ValueError::class, 'must be between 0 and 34 bytes long')
        ->and(fn () => C\I2C_SMBUS(0, C\I2C_SMBUS_WRITE, 0, C\I2C_SMBUS_BYTE_DATA, $list))->toThrow(TypeError::class, 'must be of type ?string, array given');
});

it('makes a framebuffer var zeroed, with bitfields of its own', function (): void {
    $var = new C\fb_var_screeninfo;
    $var->red->offset = 11;

    expect($var->xres)->toBe(0)
        ->and($var->green->offset)->toBe(0)
        ->and((new C\fb_var_screeninfo)->red->offset)->toBe(0);
});
