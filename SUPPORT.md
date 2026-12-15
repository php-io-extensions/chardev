# Kernel request support

27 of 47 requests in the five devices' headers.

## linux/spi/spidev.h

| Request | |
| --- | --- |
| `SPI_IOC_MESSAGE` | bound |
| `SPI_IOC_RD_MODE` | bound |
| `SPI_IOC_WR_MODE` | bound |
| `SPI_IOC_RD_LSB_FIRST` | bound |
| `SPI_IOC_WR_LSB_FIRST` | bound |
| `SPI_IOC_RD_BITS_PER_WORD` | bound |
| `SPI_IOC_WR_BITS_PER_WORD` | bound |
| `SPI_IOC_RD_MAX_SPEED_HZ` | bound |
| `SPI_IOC_WR_MAX_SPEED_HZ` | bound |
| `SPI_IOC_RD_MODE32` | bound |
| `SPI_IOC_WR_MODE32` | bound |

## linux/i2c-dev.h

| Request | |
| --- | --- |
| `I2C_RETRIES` | bound |
| `I2C_TIMEOUT` | bound |
| `I2C_SLAVE` | bound |
| `I2C_SLAVE_FORCE` | bound |
| `I2C_TENBIT` | bound |
| `I2C_FUNCS` | bound |
| `I2C_RDWR` | bound |
| `I2C_PEC` | bound |
| `I2C_SMBUS` | bound |

## linux/fb.h

| Request | |
| --- | --- |
| `FBIOGET_VSCREENINFO` | bound |
| `FBIOPUT_VSCREENINFO` | not bound: changes the display mode |
| `FBIOGET_FSCREENINFO` | bound |
| `FBIOGETCMAP` | not bound: palettes |
| `FBIOPUTCMAP` | not bound: palettes |
| `FBIOPAN_DISPLAY` | bound |
| `FBIO_CURSOR` | not bound |
| `FBIOGET_CON2FBMAP` | not bound |
| `FBIOPUT_CON2FBMAP` | not bound |
| `FBIOBLANK` | bound |
| `FBIOGET_VBLANK` | not bound |
| `FBIO_ALLOC` | not bound |
| `FBIO_FREE` | not bound |
| `FBIOGET_GLYPH` | not bound |
| `FBIOGET_HWCINFO` | not bound |
| `FBIOPUT_MODEINFO` | not bound: changes the display mode |
| `FBIOGET_DISPINFO` | not bound |
| `FBIO_WAITFORVSYNC` | bound |
| `FBIOCOPYAREA` | not bound |
| `FBIODMACOPY` | not bound |

## linux/dma-heap.h

| Request | |
| --- | --- |
| `DMA_HEAP_IOCTL_ALLOC` | bound |

## linux/dma-buf.h

| Request | |
| --- | --- |
| `DMA_BUF_IOCTL_SYNC` | bound |
| `DMA_BUF_SET_NAME` | not bound: names a buffer for debugging |
| `DMA_BUF_SET_NAME_A` | not bound: the 32-bit spelling of DMA_BUF_SET_NAME |
| `DMA_BUF_SET_NAME_B` | not bound: the 64-bit spelling of DMA_BUF_SET_NAME |
| `DMA_BUF_IOCTL_EXPORT_SYNC_FILE` | not bound: explicit fences |
| `DMA_BUF_IOCTL_IMPORT_SYNC_FILE` | not bound: explicit fences |
