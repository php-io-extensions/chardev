#include "runtime.h"

int phpcd_ioctl(int fd, unsigned long request, void *arg)
{
	int ret = ioctl(fd, request, arg);

	if (ret == -1) {
		PHPCD_G(last_errno) = errno;
	}
	return ret;
}

bool phpcd_range(zend_long value, uint32_t arg_num, zend_long max, const char *unit, zend_long *out)
{
	if (value < 0 || value > max) {
		zend_argument_value_error(arg_num, "must be between 0 and " ZEND_LONG_FMT "%s", max, unit);
		return false;
	}
	*out = value;
	return true;
}

bool phpcd_fd(zend_long value, int *out)
{
	if (value < INT_MIN || value > INT_MAX) {
		zend_argument_value_error(1, "must be between %d and %d", INT_MIN, INT_MAX);
		return false;
	}
	*out = (int) value;
	return true;
}

/* Where a PHP int is 32 bits it holds every __u32 by its bits, so nothing is refused there. */
bool phpcd_u32(zend_long value, uint32_t arg_num, __u32 *out)
{
#if SIZEOF_ZEND_LONG > 4
	zend_long v;

	if (!phpcd_range(value, arg_num, (zend_long) UINT32_MAX, "", &v)) {
		return false;
	}
	*out = (__u32) v;
#else
	(void) arg_num;
	*out = (__u32) value;
#endif
	return true;
}

bool phpcd_u16(zend_long value, uint32_t arg_num, __u16 *out)
{
	zend_long v;

	if (!phpcd_range(value, arg_num, UINT16_MAX, "", &v)) {
		return false;
	}
	*out = (__u16) v;
	return true;
}

bool phpcd_u8(zend_long value, uint32_t arg_num, __u8 *out)
{
	zend_long v;

	if (!phpcd_range(value, arg_num, UINT8_MAX, "", &v)) {
		return false;
	}
	*out = (__u8) v;
	return true;
}

bool phpcd_index(zend_long index, uint32_t count)
{
	if (index < 0 || index >= (zend_long) count) {
		zend_argument_value_error(1, "must be an index below the count, %u", count);
		return false;
	}
	return true;
}

void phpcd_fields_out(zend_object *obj, const phpcd_field *fields, size_t count, const void *from)
{
	for (size_t i = 0; i < count; i++) {
		const char *at = (const char *) from + fields[i].offset;
		zend_long value;

		switch (fields[i].size) {
			case 2: { __u16 v; memcpy(&v, at, sizeof(v)); value = (zend_long) v; break; }
			case 4: { __u32 v; memcpy(&v, at, sizeof(v)); value = (zend_long) v; break; }
			default: { __u64 v; memcpy(&v, at, sizeof(v)); value = (zend_long) v; break; }
		}
		zend_update_property_long(obj->ce, obj, fields[i].name, strlen(fields[i].name), value);
	}
}

bool phpcd_fields_in(zend_object *obj, uint32_t arg_num, const phpcd_field *fields, size_t count, void *to)
{
	for (size_t i = 0; i < count; i++) {
		char *at = (char *) to + fields[i].offset;
		zval rv, *z = zend_read_property(obj->ce, obj, fields[i].name, strlen(fields[i].name), 0, &rv);
		zend_long value;

		if (EG(exception)) {
			return false;
		}
		value = zval_get_long(z);
		if (fields[i].size == 8) {
			__u64 v = (__u64) value;
			memcpy(at, &v, sizeof(v));
			continue;
		}
#if SIZEOF_ZEND_LONG > 4
		if (value < 0 || value > (fields[i].size == 2 ? (zend_long) UINT16_MAX : (zend_long) UINT32_MAX)) {
#else
		/* A 32-bit PHP int holds every 4-byte field by its bits. */
		if (fields[i].size == 2 && (value < 0 || value > (zend_long) UINT16_MAX)) {
#endif
			zend_argument_value_error(arg_num, "property $%s does not fit its %zu-byte field", fields[i].name, fields[i].size);
			return false;
		}
		if (fields[i].size == 2) {
			__u16 v = (__u16) value;
			memcpy(at, &v, sizeof(v));
		} else {
			__u32 v = (__u32) value;
			memcpy(at, &v, sizeof(v));
		}
	}
	return true;
}

void phpcd_no_clone(zend_object_handlers *h, size_t offset, zend_object_free_obj_t free_obj)
{
	memcpy(h, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	h->offset = (int) offset;
	h->free_obj = free_obj;
	h->clone_obj = NULL;
}
