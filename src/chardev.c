/*
 * chardev: the requests and structs of Linux's character devices that have no C library over them.
 * One PHP function is one ioctl request under its C name, in the Chardev namespace.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "../stubs/errno_arginfo.h"

ZEND_DECLARE_MODULE_GLOBALS(chardev)

ZEND_FUNCTION(Chardev_errno)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG(PHPCD_G(last_errno));
}

static PHP_GINIT_FUNCTION(chardev)
{
#if defined(COMPILE_DL_CHARDEV) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	chardev_globals->last_errno = 0;
}

PHP_MINIT_FUNCTION(chardev)
{
	(void) type;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpcd_register_spidev(module_number);
	phpcd_register_i2cdev(module_number);
	phpcd_register_fb(module_number);
	phpcd_register_dma(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(chardev)
{
	(void) type;
	(void) module_number;
#if defined(COMPILE_DL_CHARDEV) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	PHPCD_G(last_errno) = 0;

	return SUCCESS;
}

PHP_MINFO_FUNCTION(chardev)
{
	(void) zend_module;
	php_info_print_table_start();
	php_info_print_table_row(2, "chardev support", "enabled");
	php_info_print_table_row(2, "Version", PHP_CHARDEV_VERSION);
	php_info_print_table_row(2, "Devices", "spidev, i2c-dev, fb, dma-heap, dma-buf");
	php_info_print_table_end();
}

zend_module_entry chardev_module_entry = {
	STANDARD_MODULE_HEADER,
	"chardev",
	NULL,
	PHP_MINIT(chardev),
	NULL,
	PHP_RINIT(chardev),
	NULL,
	PHP_MINFO(chardev),
	PHP_CHARDEV_VERSION,
	PHP_MODULE_GLOBALS(chardev),
	PHP_GINIT(chardev),
	NULL,
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_CHARDEV
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(chardev)
#endif
