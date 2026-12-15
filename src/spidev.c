#include "runtime.h"

#include <linux/spi/spi.h>
#include <linux/spi/spidev.h>

#include "../stubs/spidev_arginfo.h"

/* The most transfers SPI_MSGSIZE() can encode in a request number. */
#define PHPCD_SPI_MAX (((1 << _IOC_SIZEBITS) - 1) / (int) sizeof(struct spi_ioc_transfer))

typedef struct {
	struct spi_ioc_transfer *transfers;
	void **tx; /* the buffer bytes() made for each transfer, or NULL */
	void **rx; /* the buffer reads() made for each transfer, or NULL */
	uint32_t count;
	zend_object std;
} phpcd_spi;

static zend_class_entry *phpcd_ce_spi;
static zend_object_handlers phpcd_spi_handlers;

static zend_always_inline phpcd_spi *phpcd_spi_from(zend_object *obj)
{
	return (phpcd_spi *) ((char *) obj - XtOffsetOf(phpcd_spi, std));
}

static zend_object *phpcd_spi_create(zend_class_entry *ce)
{
	phpcd_spi *spi = zend_object_alloc(sizeof(phpcd_spi), ce);

	zend_object_std_init(&spi->std, ce);
	object_properties_init(&spi->std, ce);
	spi->std.handlers = &phpcd_spi_handlers;
	return &spi->std;
}

static void phpcd_spi_drop(void **slot)
{
	if (*slot != NULL) {
		efree(*slot);
		*slot = NULL;
	}
}

static void phpcd_spi_clear(phpcd_spi *spi)
{
	for (uint32_t i = 0; i < spi->count; i++) {
		phpcd_spi_drop(&spi->tx[i]);
		phpcd_spi_drop(&spi->rx[i]);
	}
	if (spi->transfers != NULL) {
		efree(spi->transfers);
		efree(spi->tx);
		efree(spi->rx);
	}
	spi->transfers = NULL;
	spi->tx = NULL;
	spi->rx = NULL;
	spi->count = 0;
}

static void phpcd_spi_free(zend_object *obj)
{
	phpcd_spi_clear(phpcd_spi_from(obj));
	zend_object_std_dtor(obj);
}

ZEND_METHOD(Chardev_SpiTransfers, __construct)
{
	phpcd_spi *spi = phpcd_spi_from(Z_OBJ_P(ZEND_THIS));
	zend_long count;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_range(count, 1, PHPCD_SPI_MAX, "", &count)) {
		RETURN_THROWS();
	}
	phpcd_spi_clear(spi);
	spi->transfers = ecalloc((size_t) count + 1, sizeof(struct spi_ioc_transfer));
	spi->tx = ecalloc((size_t) count + 1, sizeof(void *));
	spi->rx = ecalloc((size_t) count + 1, sizeof(void *));
	spi->count = (uint32_t) count;
}

ZEND_METHOD(Chardev_SpiTransfers, set)
{
	phpcd_spi *spi = phpcd_spi_from(Z_OBJ_P(ZEND_THIS));
	zend_long index, tx_buf, rx_buf, len, speed_hz, delay_usecs, bits_per_word, cs_change, tx_nbits, rx_nbits, word_delay_usecs;
	struct spi_ioc_transfer transfer;

	ZEND_PARSE_PARAMETERS_START(11, 11)
		Z_PARAM_LONG(index)
		Z_PARAM_LONG(tx_buf)
		Z_PARAM_LONG(rx_buf)
		Z_PARAM_LONG(len)
		Z_PARAM_LONG(speed_hz)
		Z_PARAM_LONG(delay_usecs)
		Z_PARAM_LONG(bits_per_word)
		Z_PARAM_LONG(cs_change)
		Z_PARAM_LONG(tx_nbits)
		Z_PARAM_LONG(rx_nbits)
		Z_PARAM_LONG(word_delay_usecs)
	ZEND_PARSE_PARAMETERS_END();

	memset(&transfer, 0, sizeof(transfer));
	transfer.tx_buf = (__u64) tx_buf;
	transfer.rx_buf = (__u64) rx_buf;
	if (!phpcd_index(index, spi->count)
		|| !phpcd_u32(len, 4, &transfer.len)
		|| !phpcd_u32(speed_hz, 5, &transfer.speed_hz)
		|| !phpcd_u16(delay_usecs, 6, &transfer.delay_usecs)
		|| !phpcd_u8(bits_per_word, 7, &transfer.bits_per_word)
		|| !phpcd_u8(cs_change, 8, &transfer.cs_change)
		|| !phpcd_u8(tx_nbits, 9, &transfer.tx_nbits)
		|| !phpcd_u8(rx_nbits, 10, &transfer.rx_nbits)
		|| !phpcd_u8(word_delay_usecs, 11, &transfer.word_delay_usecs)) {
		RETURN_THROWS();
	}
	phpcd_spi_drop(&spi->tx[index]);
	phpcd_spi_drop(&spi->rx[index]);
	spi->transfers[index] = transfer;
}

/* One len serves both directions, so a second buffer has to match the first: the kernel would run past a shorter one. */
static bool phpcd_spi_len(const struct spi_ioc_transfer *transfer, __u64 other, size_t length)
{
	if (length > UINT32_MAX) {
		zend_argument_value_error(2, "must be at most %u bytes", UINT32_MAX);
		return false;
	}
	if (other != 0 && transfer->len != length) {
		zend_argument_value_error(2, "must be %u bytes, the len of the transfer's other buffer", transfer->len);
		return false;
	}
	return true;
}

ZEND_METHOD(Chardev_SpiTransfers, bytes)
{
	phpcd_spi *spi = phpcd_spi_from(Z_OBJ_P(ZEND_THIS));
	struct spi_ioc_transfer *transfer;
	zend_long index;
	zend_string *bytes;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_STR(bytes)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, spi->count)) {
		RETURN_THROWS();
	}
	transfer = &spi->transfers[index];
	if (!phpcd_spi_len(transfer, transfer->rx_buf, ZSTR_LEN(bytes))) {
		RETURN_THROWS();
	}
	phpcd_spi_drop(&spi->tx[index]);
	spi->tx[index] = emalloc(ZSTR_LEN(bytes) + 1);
	memcpy(spi->tx[index], ZSTR_VAL(bytes), ZSTR_LEN(bytes));
	transfer->tx_buf = (__u64) (uintptr_t) spi->tx[index];
	transfer->len = (__u32) ZSTR_LEN(bytes);
}

ZEND_METHOD(Chardev_SpiTransfers, reads)
{
	phpcd_spi *spi = phpcd_spi_from(Z_OBJ_P(ZEND_THIS));
	struct spi_ioc_transfer *transfer;
	zend_long index, length_arg;
	__u32 length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_LONG(length_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, spi->count) || !phpcd_u32(length_arg, 2, &length)) {
		RETURN_THROWS();
	}
	transfer = &spi->transfers[index];
	if (!phpcd_spi_len(transfer, transfer->tx_buf, length)) {
		RETURN_THROWS();
	}
	phpcd_spi_drop(&spi->rx[index]);
	spi->rx[index] = ecalloc((size_t) length + 1, 1);
	transfer->rx_buf = (__u64) (uintptr_t) spi->rx[index];
	transfer->len = length;
}

ZEND_METHOD(Chardev_SpiTransfers, received)
{
	phpcd_spi *spi = phpcd_spi_from(Z_OBJ_P(ZEND_THIS));
	zend_long index;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_index(index, spi->count)) {
		RETURN_THROWS();
	}
	if (spi->rx[index] == NULL) {
		RETURN_NULL();
	}
	RETURN_STRINGL(spi->rx[index], spi->transfers[index].len);
}

ZEND_FUNCTION(Chardev_SPI_IOC_MESSAGE)
{
	zend_long fd_arg;
	zend_object *transfers;
	phpcd_spi *spi;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(transfers, phpcd_ce_spi)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	spi = phpcd_spi_from(transfers);
	/* SPI_IOC_MESSAGE(N) as spidev.h defines it, with N known only here. */
	RETURN_LONG(phpcd_ioctl(fd, _IOC(_IOC_WRITE, SPI_IOC_MAGIC, 0, SPI_MSGSIZE(spi->count)), spi->transfers));
}

ZEND_FUNCTION(Chardev_SPI_IOC_RD_MODE)
{
	zend_long fd_arg;
	zval *value;
	int fd, ret;
	__u8 read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, SPI_IOC_RD_MODE, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_SPI_IOC_WR_MODE)
{
	zend_long fd_arg, value_arg;
	int fd;
	__u8 value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(value_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u8(value_arg, 2, &value)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, SPI_IOC_WR_MODE, &value));
}

ZEND_FUNCTION(Chardev_SPI_IOC_RD_LSB_FIRST)
{
	zend_long fd_arg;
	zval *value;
	int fd, ret;
	__u8 read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, SPI_IOC_RD_LSB_FIRST, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_SPI_IOC_WR_LSB_FIRST)
{
	zend_long fd_arg, value_arg;
	int fd;
	__u8 value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(value_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u8(value_arg, 2, &value)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, SPI_IOC_WR_LSB_FIRST, &value));
}

ZEND_FUNCTION(Chardev_SPI_IOC_RD_BITS_PER_WORD)
{
	zend_long fd_arg;
	zval *value;
	int fd, ret;
	__u8 read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_SPI_IOC_WR_BITS_PER_WORD)
{
	zend_long fd_arg, value_arg;
	int fd;
	__u8 value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(value_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u8(value_arg, 2, &value)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &value));
}

ZEND_FUNCTION(Chardev_SPI_IOC_RD_MAX_SPEED_HZ)
{
	zend_long fd_arg;
	zval *value;
	int fd, ret;
	__u32 read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_SPI_IOC_WR_MAX_SPEED_HZ)
{
	zend_long fd_arg, value_arg;
	int fd;
	__u32 value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(value_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u32(value_arg, 2, &value)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &value));
}

ZEND_FUNCTION(Chardev_SPI_IOC_RD_MODE32)
{
	zend_long fd_arg;
	zval *value;
	int fd, ret;
	__u32 read = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, SPI_IOC_RD_MODE32, &read);
	if (ret != -1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, (zend_long) read);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_SPI_IOC_WR_MODE32)
{
	zend_long fd_arg, value_arg;
	int fd;
	__u32 value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(value_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u32(value_arg, 2, &value)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, SPI_IOC_WR_MODE32, &value));
}

void phpcd_register_spidev(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_spidev_symbols(module_number);
	phpcd_ce_spi = register_class_Chardev_SpiTransfers();
	phpcd_ce_spi->create_object = phpcd_spi_create;
	phpcd_no_clone(&phpcd_spi_handlers, XtOffsetOf(phpcd_spi, std), phpcd_spi_free);
}
