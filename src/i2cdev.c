#include "runtime.h"

#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include "../stubs/i2cdev_arginfo.h"

typedef struct {
	struct i2c_msg *msgs;
	void **owned; /* the buffer this object made for each message, msgs[i].len bytes, or NULL */
	uint32_t count;
	zend_object std;
} phpcd_i2c;

static zend_class_entry *phpcd_ce_i2c;
static zend_object_handlers phpcd_i2c_handlers;

static zend_always_inline phpcd_i2c *phpcd_i2c_from(zend_object *obj)
{
	return (phpcd_i2c *) ((char *) obj - XtOffsetOf(phpcd_i2c, std));
}

static zend_object *phpcd_i2c_create(zend_class_entry *ce)
{
	phpcd_i2c *i2c = zend_object_alloc(sizeof(phpcd_i2c), ce);

	zend_object_std_init(&i2c->std, ce);
	object_properties_init(&i2c->std, ce);
	i2c->std.handlers = &phpcd_i2c_handlers;
	return &i2c->std;
}

static void phpcd_i2c_own(phpcd_i2c *i2c, zend_long index, void *buffer, __u16 length)
{
	if (i2c->owned[index] != NULL) {
		efree(i2c->owned[index]);
	}
	i2c->owned[index] = buffer;
	i2c->msgs[index].buf = buffer;
	i2c->msgs[index].len = length;
}

static void phpcd_i2c_clear(phpcd_i2c *i2c)
{
	for (uint32_t i = 0; i < i2c->count; i++) {
		phpcd_i2c_own(i2c, i, NULL, 0);
	}
	if (i2c->msgs != NULL) {
		efree(i2c->msgs);
		efree(i2c->owned);
	}
	i2c->msgs = NULL;
	i2c->owned = NULL;
	i2c->count = 0;
}

static void phpcd_i2c_free(zend_object *obj)
{
	phpcd_i2c_clear(phpcd_i2c_from(obj));
	zend_object_std_dtor(obj);
}

ZEND_METHOD(Chardev_I2cMessages, __construct)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long count_arg;
	__u16 count;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(count_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_u16(count_arg, 1, &count)) {
		RETURN_THROWS();
	}
	phpcd_i2c_clear(i2c);
	i2c->msgs = ecalloc((size_t) count + 1, sizeof(struct i2c_msg));
	i2c->owned = ecalloc((size_t) count + 1, sizeof(void *));
	i2c->count = count;
}

ZEND_METHOD(Chardev_I2cMessages, set)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long index, addr, flags, len, buf;
	struct i2c_msg msg;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(index)
		Z_PARAM_LONG(addr)
		Z_PARAM_LONG(flags)
		Z_PARAM_LONG(len)
		Z_PARAM_LONG(buf)
	ZEND_PARSE_PARAMETERS_END();

	memset(&msg, 0, sizeof(msg));
	if (!phpcd_index(index, i2c->count)
		|| !phpcd_u16(addr, 2, &msg.addr)
		|| !phpcd_u16(flags, 3, &msg.flags)
		|| !phpcd_u16(len, 4, &msg.len)) {
		RETURN_THROWS();
	}
	msg.buf = (__u8 *) (uintptr_t) buf;
	phpcd_i2c_own(i2c, index, NULL, 0);
	i2c->msgs[index] = msg;
}

ZEND_METHOD(Chardev_I2cMessages, bytes)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long index;
	zend_string *bytes;
	zend_long length;
	void *buffer;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_STR(bytes)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, i2c->count) || !phpcd_range((zend_long) ZSTR_LEN(bytes), 2, UINT16_MAX, " bytes long", &length)) {
		RETURN_THROWS();
	}
	buffer = emalloc((size_t) length + 1);
	memcpy(buffer, ZSTR_VAL(bytes), (size_t) length);
	phpcd_i2c_own(i2c, index, buffer, (__u16) length);
}

ZEND_METHOD(Chardev_I2cMessages, reads)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long index, length_arg;
	__u16 length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_LONG(length_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, i2c->count) || !phpcd_u16(length_arg, 2, &length)) {
		RETURN_THROWS();
	}
	phpcd_i2c_own(i2c, index, ecalloc((size_t) length + 1, 1), length);
}

ZEND_METHOD(Chardev_I2cMessages, received)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long index;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, i2c->count)) {
		RETURN_THROWS();
	}
	if (i2c->owned[index] == NULL) {
		RETURN_NULL();
	}
	RETURN_STRINGL(i2c->owned[index], i2c->msgs[index].len);
}

ZEND_METHOD(Chardev_I2cMessages, copy)
{
	phpcd_i2c *i2c = phpcd_i2c_from(Z_OBJ_P(ZEND_THIS));
	zend_long index, offset, address, length;
	zend_long held;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(index)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG(address)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, i2c->count)) {
		RETURN_THROWS();
	}
	held = i2c->owned[index] == NULL ? 0 : i2c->msgs[index].len;
	if (!phpcd_range(offset, 2, held, ", the bytes the buffer holds", &offset)
		|| !phpcd_range(length, 4, UINT16_MAX - offset, " bytes: a message's len is 16 bits", &length)) {
		RETURN_THROWS();
	}
	if (offset + length > held || i2c->owned[index] == NULL) {
		i2c->owned[index] = erealloc(i2c->owned[index], (size_t) (offset + length) + 1);
		i2c->msgs[index].buf = i2c->owned[index];
		i2c->msgs[index].len = (__u16) (offset + length);
	}
	if (length > 0) {
		memcpy((char *) i2c->owned[index] + offset, (const void *) (uintptr_t) address, (size_t) length);
	}
}

ZEND_FUNCTION(Chardev_I2C_RETRIES)
{
	zend_long fd_arg, retries;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(retries)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_RETRIES, (void *) (uintptr_t) retries));
}

ZEND_FUNCTION(Chardev_I2C_TIMEOUT)
{
	zend_long fd_arg, timeout;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(timeout)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_TIMEOUT, (void *) (uintptr_t) timeout));
}

ZEND_FUNCTION(Chardev_I2C_SLAVE)
{
	zend_long fd_arg, address;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(address)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_SLAVE, (void *) (uintptr_t) address));
}

ZEND_FUNCTION(Chardev_I2C_SLAVE_FORCE)
{
	zend_long fd_arg, address;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(address)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_SLAVE_FORCE, (void *) (uintptr_t) address));
}

ZEND_FUNCTION(Chardev_I2C_TENBIT)
{
	zend_long fd_arg, select;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(select)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_TENBIT, (void *) (uintptr_t) select));
}

ZEND_FUNCTION(Chardev_I2C_PEC)
{
	zend_long fd_arg, select;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(select)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, I2C_PEC, (void *) (uintptr_t) select));
}

ZEND_FUNCTION(Chardev_I2C_FUNCS)
{
	zend_long fd_arg;
	zval *funcs;
	int fd, ret;
	unsigned long read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(funcs)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, I2C_FUNCS, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(funcs, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_I2C_RDWR)
{
	zend_long fd_arg;
	zend_object *messages;
	phpcd_i2c *i2c;
	struct i2c_rdwr_ioctl_data data;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(messages, phpcd_ce_i2c)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	i2c = phpcd_i2c_from(messages);
	data.msgs = i2c->msgs;
	data.nmsgs = i2c->count;
	RETURN_LONG(phpcd_ioctl(fd, I2C_RDWR, &data));
}

ZEND_FUNCTION(Chardev_I2C_SMBUS)
{
	zend_long fd_arg, read_write, command, size;
	zval *data_arg;
	zend_string *data_bytes;
	zend_long data_len;
	struct i2c_smbus_ioctl_data request;
	union i2c_smbus_data data;
	int fd, ret;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(read_write)
		Z_PARAM_LONG(command)
		Z_PARAM_LONG(size)
		Z_PARAM_STR_EX(data_bytes, 1, 1)
	ZEND_PARSE_PARAMETERS_END();

	data_arg = ZEND_CALL_ARG(execute_data, 5);
	memset(&request, 0, sizeof(request));
	memset(&data, 0, sizeof(data));
	if (!phpcd_fd(fd_arg, &fd)
		|| !phpcd_u8(read_write, 2, &request.read_write)
		|| !phpcd_u8(command, 3, &request.command)
		|| !phpcd_u32(size, 4, &request.size)) {
		RETURN_THROWS();
	}
	if (data_bytes != NULL) {
		if (!phpcd_range((zend_long) ZSTR_LEN(data_bytes), 5, sizeof(data), " bytes long", &data_len)) {
			RETURN_THROWS();
		}
		memcpy(&data, ZSTR_VAL(data_bytes), (size_t) data_len);
		request.data = &data;
	}
	ret = phpcd_ioctl(fd, I2C_SMBUS, &request);
	if (ret != -1 && request.data != NULL) {
		ZEND_TRY_ASSIGN_REF_STRINGL(data_arg, (const char *) &data, sizeof(data));
	}
	RETURN_LONG(ret);
}

void phpcd_register_i2cdev(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_i2cdev_symbols(module_number);
	phpcd_ce_i2c = register_class_Chardev_I2cMessages();
	phpcd_ce_i2c->create_object = phpcd_i2c_create;
	phpcd_no_clone(&phpcd_i2c_handlers, XtOffsetOf(phpcd_i2c, std), phpcd_i2c_free);
}
