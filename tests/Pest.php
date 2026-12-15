<?php

declare(strict_types=1);

if (! extension_loaded('chardev')) {
    throw new RuntimeException('The chardev extension is not loaded; run bash install-debian-trixie.sh');
}

/** Opens $path and answers [stream, descriptor]. The descriptor closes with the stream, so keep both. */
function openFd(string $path, string $mode = 'r+'): array
{
    $open = fn (): array => array_filter(
        scandir('/proc/self/fd'),
        fn (string $fd): bool => ctype_digit($fd) && is_link("/proc/self/fd/{$fd}") && readlink("/proc/self/fd/{$fd}") === realpath($path),
    );
    $before = $open();
    $stream = fopen($path, $mode);
    foreach (array_diff($open(), $before) as $fd) {
        return [$stream, (int) $fd];
    }

    throw new RuntimeException("No descriptor for {$path}");
}

/** Skips the test unless $path can be opened for reading and writing. */
function requireDevice(string $path): void
{
    if (! is_readable($path) || ! is_writable($path)) {
        test()->markTestSkipped("{$path} is not here, or this user cannot open it");
    }
}

/** Native memory for the tests that hand an address over comes from ext-posi. */
function requirePosi(): void
{
    if (! function_exists('posi_mem_alloc')) {
        test()->markTestSkipped('no ext-posi with posi_mem_alloc(): it makes the native memory this test points at');
    }
}

/** The device an environment variable names, for the buses a test may only drive when asked to. */
function requireBus(string $variable, string $example): string
{
    $value = getenv($variable);
    if ($value === false || $value === '') {
        test()->markTestSkipped("set {$variable}, such as {$example}, to run this on a real bus");
    }

    return $value;
}
