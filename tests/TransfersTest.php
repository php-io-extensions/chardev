<?php

declare(strict_types=1);

use Chardev as C;

it('holds only as many transfers as one request can carry', function (): void {
    expect(new C\SpiTransfers(511))->toBeInstanceOf(C\SpiTransfers::class)
        ->and(fn () => new C\SpiTransfers(512))->toThrow(ValueError::class, 'must be between 0 and 511')
        ->and(fn () => (new C\SpiTransfers(2))->bytes(2, 'x'))->toThrow(ValueError::class, 'must be an index below the count, 2');
});

it('keeps one length for both directions of a transfer', function (): void {
    $transfers = new C\SpiTransfers(1);
    $transfers->bytes(0, 'four');

    expect(fn () => $transfers->reads(0, 5))->toThrow(ValueError::class, "must be 4 bytes, the len of the transfer's other buffer");

    $transfers->reads(0, 4);
    expect($transfers->received(0))->toBe("\0\0\0\0")
        ->and(fn () => $transfers->bytes(0, 'longer'))->toThrow(ValueError::class, 'must be 4 bytes');
});

it('lets its buffers go when a transfer is set again', function (): void {
    $transfers = new C\SpiTransfers(1);
    $transfers->reads(0, 4);
    $transfers->set(0, 0, 0, 0, 1_000_000, 0, 8, 0, 0, 0, 0);

    expect($transfers->received(0))->toBeNull();
});

it('joins a lead byte and memory into one I2C message', function (): void {
    requirePosi();
    $address = posi_mem_alloc(6);
    posi_mem_write($address, 'pixels');

    $messages = new C\I2cMessages(1);
    $messages->set(0, 0x3C, 0, 0, 0);
    $messages->bytes(0, "\x40");
    $messages->copy(0, 1, $address, 3);
    $messages->copy(0, 4, $address + 3, 3);

    expect($messages->received(0))->toBe("\x40pixels")
        ->and(fn () => $messages->copy(0, 8, $address, 1))->toThrow(ValueError::class, 'must be between 0 and 7')
        ->and(fn () => $messages->copy(0, 7, $address, 65_535))->toThrow(ValueError::class, 'must be between 0 and 65528 bytes')
        ->and(fn () => $messages->bytes(0, str_repeat('x', 65_536)))->toThrow(ValueError::class, 'must be between 0 and 65535 bytes long');
});

it('cannot be cloned or serialized', function (object $owner): void {
    expect(fn () => clone $owner)->toThrow(Error::class)
        ->and(fn () => serialize($owner))->toThrow(Exception::class);
})->with([fn () => new C\SpiTransfers(1), fn () => new C\I2cMessages(1)]);
