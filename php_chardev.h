#ifndef PHP_CHARDEV_H
#define PHP_CHARDEV_H

extern zend_module_entry chardev_module_entry;
#define phpext_chardev_ptr &chardev_module_entry

#define PHP_CHARDEV_VERSION "0.12.0"

#if defined(ZTS) && defined(COMPILE_DL_CHARDEV)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
