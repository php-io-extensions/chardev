#include "runtime.h"

#include <fcntl.h>
#include <linux/dma-buf.h>
#include <linux/dma-heap.h>

#include "../stubs/dma_arginfo.h"

static zend_class_entry *phpcd_ce_allocation;

static const phpcd_field phpcd_allocation[] = {
	PHPCD_FIELD(struct dma_heap_allocation_data, len),
	PHPCD_FIELD(struct dma_heap_allocation_data, fd),
	PHPCD_FIELD(struct dma_heap_allocation_data, fd_flags),
	PHPCD_FIELD(struct dma_heap_allocation_data, heap_flags),
};

ZEND_FUNCTION(Chardev_DMA_HEAP_IOCTL_ALLOC)
{
	const size_t fields = sizeof(phpcd_allocation) / sizeof(phpcd_allocation[0]);
	zend_long fd_arg;
	zend_object *data_obj;
	struct dma_heap_allocation_data data;
	int fd, ret;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(data_obj, phpcd_ce_allocation)
	ZEND_PARSE_PARAMETERS_END();

	memset(&data, 0, sizeof(data));
	if (!phpcd_fd(fd_arg, &fd) || !phpcd_fields_in(data_obj, 2, phpcd_allocation, fields, &data)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, DMA_HEAP_IOCTL_ALLOC, &data);
	if (ret != -1) {
		phpcd_fields_out(data_obj, phpcd_allocation, fields, &data);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_DMA_BUF_IOCTL_SYNC)
{
	zend_long fd_arg, flags;
	struct dma_buf_sync sync;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(flags)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	sync.flags = (__u64) flags;
	RETURN_LONG(phpcd_ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync));
}

void phpcd_register_dma(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_dma_symbols(module_number);
	phpcd_ce_allocation = register_class_Chardev_dma_heap_allocation_data();
}
