<?php

declare(strict_types=1);

/**
 * Writes SUPPORT.md from the installed kernel headers: every ioctl request they define, and whether a
 * stub binds it. Linux only: it reads /usr/include/linux.
 */

const REASONS = [
    'DMA_BUF_SET_NAME' => 'names a buffer for debugging',
    'DMA_BUF_SET_NAME_A' => 'the 32-bit spelling of DMA_BUF_SET_NAME',
    'DMA_BUF_SET_NAME_B' => 'the 64-bit spelling of DMA_BUF_SET_NAME',
    'DMA_BUF_IOCTL_EXPORT_SYNC_FILE' => 'explicit fences',
    'DMA_BUF_IOCTL_IMPORT_SYNC_FILE' => 'explicit fences',
    'FBIOPUT_VSCREENINFO' => 'changes the display mode',
    'FBIOPUT_MODEINFO' => 'changes the display mode',
    'FBIOGETCMAP' => 'palettes',
    'FBIOPUTCMAP' => 'palettes',
];

$requests = [
    'linux/spi/spidev.h' => '/^#define\s+(SPI_IOC_(?:RD_|WR_|MESSAGE)\w*)/m',
    'linux/i2c-dev.h' => '/^#define\s+(I2C_(?:RETRIES|TIMEOUT|SLAVE|SLAVE_FORCE|TENBIT|FUNCS|RDWR|PEC|SMBUS))\s/m',
    'linux/fb.h' => '/^#define\s+(FBIO\w+)/m',
    'linux/dma-heap.h' => '/^#define\s+(DMA_HEAP_IOCTL_\w+)/m',
    'linux/dma-buf.h' => '/^#define\s+(DMA_BUF_(?:IOCTL|SET)_\w+)/m',
];

$bound = [];
foreach (glob(__DIR__.'/../stubs/*.stub.php') as $stub) {
    preg_match_all('/^    function (\w+)\(/m', (string) file_get_contents($stub), $matches);
    $bound = [...$bound, ...array_diff($matches[1], ['errno'])];
}

$have = 0;
$total = 0;
$tables = '';
foreach ($requests as $header => $pattern) {
    preg_match_all($pattern, (string) file_get_contents("/usr/include/{$header}"), $matches);
    $names = array_values(array_unique($matches[1]));
    $total += count($names);
    $have += count(array_intersect($names, $bound));
    $tables .= "\n## {$header}\n\n| Request | |\n| --- | --- |\n";
    foreach ($names as $name) {
        $tables .= "| `{$name}` | ".(in_array($name, $bound, true) ? 'bound' : 'not bound'.(isset(REASONS[$name]) ? ': '.REASONS[$name] : ''))." |\n";
    }
    $bound = array_diff($bound, $names);
}
if ($bound !== []) {
    fwrite(STDERR, 'a stub names a request the headers do not define: '.implode(', ', $bound)."\n");
    exit(1);
}

file_put_contents(__DIR__.'/../SUPPORT.md', "# Kernel request support\n\n{$have} of {$total} requests in the five devices' headers.\n{$tables}");
echo "{$have}/{$total}\n";
