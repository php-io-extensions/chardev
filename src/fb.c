#include "runtime.h"

#include <linux/fb.h>

#include "../stubs/fb_arginfo.h"

#define PHPCD_COUNT(table) (sizeof(table) / sizeof((table)[0]))

static zend_class_entry *phpcd_ce_bitfield;
static zend_class_entry *phpcd_ce_fix;
static zend_class_entry *phpcd_ce_var;

static const phpcd_field phpcd_bitfield[] = {
	PHPCD_FIELD(struct fb_bitfield, offset),
	PHPCD_FIELD(struct fb_bitfield, length),
	PHPCD_FIELD(struct fb_bitfield, msb_right),
};

static const phpcd_field phpcd_fix[] = {
	PHPCD_FIELD(struct fb_fix_screeninfo, smem_start),
	PHPCD_FIELD(struct fb_fix_screeninfo, smem_len),
	PHPCD_FIELD(struct fb_fix_screeninfo, type),
	PHPCD_FIELD(struct fb_fix_screeninfo, type_aux),
	PHPCD_FIELD(struct fb_fix_screeninfo, visual),
	PHPCD_FIELD(struct fb_fix_screeninfo, xpanstep),
	PHPCD_FIELD(struct fb_fix_screeninfo, ypanstep),
	PHPCD_FIELD(struct fb_fix_screeninfo, ywrapstep),
	PHPCD_FIELD(struct fb_fix_screeninfo, line_length),
	PHPCD_FIELD(struct fb_fix_screeninfo, mmio_start),
	PHPCD_FIELD(struct fb_fix_screeninfo, mmio_len),
	PHPCD_FIELD(struct fb_fix_screeninfo, accel),
	PHPCD_FIELD(struct fb_fix_screeninfo, capabilities),
};

static const phpcd_field phpcd_var[] = {
	PHPCD_FIELD(struct fb_var_screeninfo, xres),
	PHPCD_FIELD(struct fb_var_screeninfo, yres),
	PHPCD_FIELD(struct fb_var_screeninfo, xres_virtual),
	PHPCD_FIELD(struct fb_var_screeninfo, yres_virtual),
	PHPCD_FIELD(struct fb_var_screeninfo, xoffset),
	PHPCD_FIELD(struct fb_var_screeninfo, yoffset),
	PHPCD_FIELD(struct fb_var_screeninfo, bits_per_pixel),
	PHPCD_FIELD(struct fb_var_screeninfo, grayscale),
	PHPCD_FIELD(struct fb_var_screeninfo, nonstd),
	PHPCD_FIELD(struct fb_var_screeninfo, activate),
	PHPCD_FIELD(struct fb_var_screeninfo, height),
	PHPCD_FIELD(struct fb_var_screeninfo, width),
	PHPCD_FIELD(struct fb_var_screeninfo, accel_flags),
	PHPCD_FIELD(struct fb_var_screeninfo, pixclock),
	PHPCD_FIELD(struct fb_var_screeninfo, left_margin),
	PHPCD_FIELD(struct fb_var_screeninfo, right_margin),
	PHPCD_FIELD(struct fb_var_screeninfo, upper_margin),
	PHPCD_FIELD(struct fb_var_screeninfo, lower_margin),
	PHPCD_FIELD(struct fb_var_screeninfo, hsync_len),
	PHPCD_FIELD(struct fb_var_screeninfo, vsync_len),
	PHPCD_FIELD(struct fb_var_screeninfo, sync),
	PHPCD_FIELD(struct fb_var_screeninfo, vmode),
	PHPCD_FIELD(struct fb_var_screeninfo, rotate),
	PHPCD_FIELD(struct fb_var_screeninfo, colorspace),
};

static const phpcd_field phpcd_colours[] = {
	PHPCD_FIELD(struct fb_var_screeninfo, red),
	PHPCD_FIELD(struct fb_var_screeninfo, green),
	PHPCD_FIELD(struct fb_var_screeninfo, blue),
	PHPCD_FIELD(struct fb_var_screeninfo, transp),
};

static void phpcd_var_out(zend_object *obj, const struct fb_var_screeninfo *var)
{
	phpcd_fields_out(obj, phpcd_var, PHPCD_COUNT(phpcd_var), var);
	for (size_t i = 0; i < PHPCD_COUNT(phpcd_colours); i++) {
		zval bitfield;

		object_init_ex(&bitfield, phpcd_ce_bitfield);
		phpcd_fields_out(Z_OBJ(bitfield), phpcd_bitfield, PHPCD_COUNT(phpcd_bitfield), (const char *) var + phpcd_colours[i].offset);
		zend_update_property(obj->ce, obj, phpcd_colours[i].name, strlen(phpcd_colours[i].name), &bitfield);
		zval_ptr_dtor(&bitfield);
	}
}

static bool phpcd_var_in(zend_object *obj, uint32_t arg_num, struct fb_var_screeninfo *var)
{
	memset(var, 0, sizeof(*var));
	if (!phpcd_fields_in(obj, arg_num, phpcd_var, PHPCD_COUNT(phpcd_var), var)) {
		return false;
	}
	for (size_t i = 0; i < PHPCD_COUNT(phpcd_colours); i++) {
		zval rv, *bitfield = zend_read_property(obj->ce, obj, phpcd_colours[i].name, strlen(phpcd_colours[i].name), 0, &rv);

		if (EG(exception)
			|| !phpcd_fields_in(Z_OBJ_P(bitfield), arg_num, phpcd_bitfield, PHPCD_COUNT(phpcd_bitfield), (char *) var + phpcd_colours[i].offset)) {
			return false;
		}
	}
	return true;
}

/* A new one is the struct zeroed, its four bitfields included. */
static zend_object *phpcd_var_create(zend_class_entry *ce)
{
	zend_object *obj = zend_objects_new(ce);
	struct fb_var_screeninfo var;

	object_properties_init(obj, ce);
	memset(&var, 0, sizeof(var));
	phpcd_var_out(obj, &var);
	return obj;
}

ZEND_FUNCTION(Chardev_FBIOGET_VSCREENINFO)
{
	zend_long fd_arg;
	zend_object *var_obj;
	struct fb_var_screeninfo var;
	int fd, ret;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(var_obj, phpcd_ce_var)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	memset(&var, 0, sizeof(var));
	ret = phpcd_ioctl(fd, FBIOGET_VSCREENINFO, &var);
	if (ret != -1) {
		phpcd_var_out(var_obj, &var);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_FBIOGET_FSCREENINFO)
{
	zend_long fd_arg;
	zend_object *fix_obj;
	struct fb_fix_screeninfo fix;
	int fd, ret;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(fix_obj, phpcd_ce_fix)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	memset(&fix, 0, sizeof(fix));
	ret = phpcd_ioctl(fd, FBIOGET_FSCREENINFO, &fix);
	if (ret != -1) {
		zend_update_property_stringl(fix_obj->ce, fix_obj, "id", sizeof("id") - 1, fix.id, strnlen(fix.id, sizeof(fix.id)));
		phpcd_fields_out(fix_obj, phpcd_fix, PHPCD_COUNT(phpcd_fix), &fix);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_FBIOPAN_DISPLAY)
{
	zend_long fd_arg;
	zend_object *var_obj;
	struct fb_var_screeninfo var;
	int fd, ret;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_OBJ_OF_CLASS(var_obj, phpcd_ce_var)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_var_in(var_obj, 2, &var)) {
		RETURN_THROWS();
	}
	ret = phpcd_ioctl(fd, FBIOPAN_DISPLAY, &var);
	if (ret != -1) {
		phpcd_var_out(var_obj, &var);
	}
	RETURN_LONG(ret);
}

ZEND_FUNCTION(Chardev_FBIOBLANK)
{
	zend_long fd_arg, blank;
	int fd;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(blank)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, FBIOBLANK, (void *) (uintptr_t) blank));
}

ZEND_FUNCTION(Chardev_FBIO_WAITFORVSYNC)
{
	zend_long fd_arg, crtc_arg;
	int fd;
	__u32 crtc;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd_arg)
		Z_PARAM_LONG(crtc_arg)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpcd_fd(fd_arg, &fd) || !phpcd_u32(crtc_arg, 2, &crtc)) {
		RETURN_THROWS();
	}
	RETURN_LONG(phpcd_ioctl(fd, FBIO_WAITFORVSYNC, &crtc));
}

void phpcd_register_fb(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	register_fb_symbols(module_number);
	phpcd_ce_bitfield = register_class_Chardev_fb_bitfield();
	phpcd_ce_fix = register_class_Chardev_fb_fix_screeninfo();
	phpcd_ce_var = register_class_Chardev_fb_var_screeninfo();
	phpcd_ce_var->create_object = phpcd_var_create;
}
