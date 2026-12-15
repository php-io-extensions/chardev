<?php

declare(strict_types=1);

use Chardev as C;

// The framebuffer and heap tests only read and allocate, so they run wherever the device is. A bus may
// have anything wired to it, so those two run only on the device an environment variable names.

it("reads a framebuffer's size and layout", function (): void {
    requireDevice('/dev/fb0');
    [$stream, $fd] = openFd('/dev/fb0');
    $var = new C\fb_var_screeninfo;
    $fix = new C\fb_fix_screeninfo;

    expect(C\FBIOGET_VSCREENINFO($fd, $var))->toBe(0)
        ->and(C\FBIOGET_FSCREENINFO($fd, $fix))->toBe(0)
        ->and("{$var->xres_virtual},{$var->yres_virtual}")->toBe(trim(file_get_contents('/sys/class/graphics/fb0/virtual_size')))
        ->and($var->bits_per_pixel)->toBe((int) file_get_contents('/sys/class/graphics/fb0/bits_per_pixel'))
        ->and($fix->line_length)->toBe((int) file_get_contents('/sys/class/graphics/fb0/stride'))
        ->and($fix->id)->toBe(trim(file_get_contents('/sys/class/graphics/fb0/name')))
        ->and($var->red->length)->toBeGreaterThan(0);
    fclose($stream);
});

it('allocates a buffer from a heap and brackets access to it', function (): void {
    requireDevice('/dev/dma_heap/system');
    requirePosi();
    $heap = posix_open('/dev/dma_heap/system', O_RDWR | O_CLOEXEC);
    $data = new C\dma_heap_allocation_data;
    $data->len = 8192;
    $data->fd_flags = O_RDWR | O_CLOEXEC;

    expect(C\DMA_HEAP_IOCTL_ALLOC($heap, $data))->toBe(0)
        ->and($data->fd)->toBeGreaterThan(0)
        ->and(C\DMA_BUF_IOCTL_SYNC($data->fd, C\DMA_BUF_SYNC_START | C\DMA_BUF_SYNC_RW))->toBe(0)
        ->and(C\DMA_BUF_IOCTL_SYNC($data->fd, C\DMA_BUF_SYNC_END | C\DMA_BUF_SYNC_RW))->toBe(0);
    posix_close($data->fd);
    posix_close($heap);
});

it("sends strings and memory in one SPI message, through the controller's own loopback", function (): void {
    $path = requireBus('CHARDEV_SPI', '/dev/spidev0.1');
    requirePosi();
    $fd = posix_open($path, O_RDWR | O_CLOEXEC);
    C\SPI_IOC_RD_MODE32($fd, $mode);
    if (C\SPI_IOC_WR_MODE32($fd, $mode | C\SPI_LOOP) !== 0) {
        posix_close($fd);
        test()->markTestSkipped("{$path}'s controller has no loopback mode");
    }
    $from = posi_mem_alloc(300);
    $into = posi_mem_alloc(300);
    posi_mem_write($from, random_bytes(300));

    $transfers = new C\SpiTransfers(2);
    $transfers->set(0, 0, 0, 0, 1_000_000, 0, 8, 0, 0, 0, 0);
    $transfers->bytes(0, 'hello');
    $transfers->reads(0, 5);
    $transfers->set(1, $from, $into, 300, 1_000_000, 0, 8, 0, 0, 0, 0);
    $sent = C\SPI_IOC_MESSAGE($fd, $transfers);
    C\SPI_IOC_WR_MODE32($fd, $mode);
    posix_close($fd);

    expect($sent)->toBe(305)
        ->and($transfers->received(0))->toBe('hello')
        ->and(posi_mem_read($into, 300))->toBe(posi_mem_read($from, 300));
});

it('reads a byte from a chip on a real I2C bus, and is refused where no chip answers', function (): void {
    [$path, $chip, $empty] = explode(',', requireBus('CHARDEV_I2C', '/dev/i2c-1,0x3c,0x50'));
    [$stream, $fd] = openFd($path);
    $read = function (string $address) use ($fd): array {
        $messages = new C\I2cMessages(1);
        $messages->set(0, intval($address, 0), C\I2C_M_RD, 0, 0);
        $messages->reads(0, 1);

        return [C\I2C_RDWR($fd, $messages), $messages->received(0)];
    };

    [$done, $byte] = $read($chip);
    expect(C\I2C_FUNCS($fd, $funcs))->toBe(0)
        ->and($funcs & C\I2C_FUNC_I2C)->toBe(C\I2C_FUNC_I2C)
        ->and($done)->toBe(1)
        ->and(C\I2C_SLAVE($fd, intval($chip, 0)))->toBe(0);

    $data = '';
    expect(C\I2C_SMBUS($fd, C\I2C_SMBUS_READ, 0, C\I2C_SMBUS_BYTE, $data))->toBe(0)
        ->and($data[0])->toBe($byte)
        ->and(strlen($data))->toBe(C\I2C_SMBUS_BLOCK_MAX + 2)
        ->and($read($empty)[0])->toBe(-1);
    fclose($stream);
});
