#ifndef PHPCD_RUNTIME_H
#define PHPCD_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_chardev.h"

#include <sys/ioctl.h>
#include <linux/types.h>

#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

ZEND_BEGIN_MODULE_GLOBALS(chardev)
	int last_errno; /* errno of the last request that answered -1 */
ZEND_END_MODULE_GLOBALS(chardev)

ZEND_EXTERN_MODULE_GLOBALS(chardev)
#define PHPCD_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(chardev, v)

/* ioctl(fd, request, arg), its errno kept when it answers -1. */
int phpcd_ioctl(int fd, unsigned long request, void *arg);

/* A PHP int as the C integer type the parameter has: false, with a ValueError, when it does not fit. */
bool phpcd_fd(zend_long value, int *out);
bool phpcd_u32(zend_long value, uint32_t arg_num, __u32 *out);
bool phpcd_u16(zend_long value, uint32_t arg_num, __u16 *out);
bool phpcd_u8(zend_long value, uint32_t arg_num, __u8 *out);
/* False, with a ValueError, unless 0 <= value <= max. The message ends with unit, such as " bytes" for a length. */
bool phpcd_range(zend_long value, uint32_t arg_num, zend_long max, const char *unit, zend_long *out);
/* False, with a ValueError, unless 0 <= index < count. */
bool phpcd_index(zend_long index, uint32_t count);

/* One integer field of a struct, and the PHP property that mirrors it. */
typedef struct {
	const char *name;
	size_t offset;
	size_t size;
} phpcd_field;

#define PHPCD_FIELD(type, field) { #field, offsetof(type, field), sizeof(((type *) 0)->field) }

void phpcd_fields_out(zend_object *obj, const phpcd_field *fields, size_t count, const void *from);
/* False, with an exception, when a property does not fit its field. */
bool phpcd_fields_in(zend_object *obj, uint32_t arg_num, const phpcd_field *fields, size_t count, void *to);

/* No clone: for the classes that own memory. */
void phpcd_no_clone(zend_object_handlers *h, size_t offset, zend_object_free_obj_t free_obj);

void phpcd_register_spidev(int module_number);
void phpcd_register_i2cdev(int module_number);
void phpcd_register_fb(int module_number);
void phpcd_register_dma(int module_number);

#endif
