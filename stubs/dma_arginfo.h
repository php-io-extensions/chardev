/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 302739485bf88cbe69cbd12f937f15daf9b140df */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_DMA_HEAP_IOCTL_ALLOC, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, data, Chardev\\dma_heap_allocation_data, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_DMA_BUF_IOCTL_SYNC, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(Chardev_DMA_HEAP_IOCTL_ALLOC);
ZEND_FUNCTION(Chardev_DMA_BUF_IOCTL_SYNC);

static const zend_function_entry ext_functions[] = {
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "DMA_HEAP_IOCTL_ALLOC"), zif_Chardev_DMA_HEAP_IOCTL_ALLOC, arginfo_Chardev_DMA_HEAP_IOCTL_ALLOC, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "DMA_BUF_IOCTL_SYNC"), zif_Chardev_DMA_BUF_IOCTL_SYNC, arginfo_Chardev_DMA_BUF_IOCTL_SYNC, 0, NULL, NULL)
	ZEND_FE_END
};

static void register_dma_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("Chardev\\DMA_HEAP_VALID_FD_FLAGS", DMA_HEAP_VALID_FD_FLAGS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_HEAP_VALID_HEAP_FLAGS", DMA_HEAP_VALID_HEAP_FLAGS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_READ", DMA_BUF_SYNC_READ, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_WRITE", DMA_BUF_SYNC_WRITE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_RW", DMA_BUF_SYNC_RW, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_START", DMA_BUF_SYNC_START, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_END", DMA_BUF_SYNC_END, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_SYNC_VALID_FLAGS_MASK", DMA_BUF_SYNC_VALID_FLAGS_MASK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\DMA_BUF_NAME_LEN", DMA_BUF_NAME_LEN, CONST_PERSISTENT);
}

static zend_class_entry *register_class_Chardev_dma_heap_allocation_data(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Chardev", "dma_heap_allocation_data", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_len_default_value;
	ZVAL_LONG(&property_len_default_value, 0);
	zend_string *property_len_name = zend_string_init("len", sizeof("len") - 1, 1);
	zend_declare_typed_property(class_entry, property_len_name, &property_len_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_len_name);

	zval property_fd_default_value;
	ZVAL_LONG(&property_fd_default_value, 0);
	zend_string *property_fd_name = zend_string_init("fd", sizeof("fd") - 1, 1);
	zend_declare_typed_property(class_entry, property_fd_name, &property_fd_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_fd_name);

	zval property_fd_flags_default_value;
	ZVAL_LONG(&property_fd_flags_default_value, 0);
	zend_string *property_fd_flags_name = zend_string_init("fd_flags", sizeof("fd_flags") - 1, 1);
	zend_declare_typed_property(class_entry, property_fd_flags_name, &property_fd_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_fd_flags_name);

	zval property_heap_flags_default_value;
	ZVAL_LONG(&property_heap_flags_default_value, 0);
	zend_string *property_heap_flags_name = zend_string_init("heap_flags", sizeof("heap_flags") - 1, 1);
	zend_declare_typed_property(class_entry, property_heap_flags_name, &property_heap_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_heap_flags_name);

	return class_entry;
}
