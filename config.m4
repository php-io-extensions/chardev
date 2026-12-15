PHP_ARG_ENABLE([chardev],
  [whether to enable chardev support],
  [AS_HELP_STRING([--enable-chardev], [Enable the Linux character device bindings])],
  [no])

if test "$PHP_CHARDEV" != "no"; then
  dnl Kernel headers only: there is no library to link.
  AC_CHECK_HEADERS([linux/spi/spidev.h linux/i2c.h linux/i2c-dev.h linux/fb.h linux/dma-heap.h linux/dma-buf.h],
    [],
    [AC_MSG_ERROR([a Linux kernel header is missing; install linux-libc-dev])],
    [#include <linux/types.h>])

  PHP_NEW_EXTENSION([chardev],
    [src/chardev.c src/runtime.c src/spidev.c src/i2cdev.c src/fb.c src/dma.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
