/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 1091f8a801c9abd557eb8b14cd9a427b1656d735 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_FBIOGET_VSCREENINFO, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, var, Chardev\\fb_var_screeninfo, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_FBIOGET_FSCREENINFO, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, fix, Chardev\\fb_fix_screeninfo, 0)
ZEND_END_ARG_INFO()

#define arginfo_Chardev_FBIOPAN_DISPLAY arginfo_Chardev_FBIOGET_VSCREENINFO

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_FBIOBLANK, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, blank, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_Chardev_FBIO_WAITFORVSYNC, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, crtc, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(Chardev_FBIOGET_VSCREENINFO);
ZEND_FUNCTION(Chardev_FBIOGET_FSCREENINFO);
ZEND_FUNCTION(Chardev_FBIOPAN_DISPLAY);
ZEND_FUNCTION(Chardev_FBIOBLANK);
ZEND_FUNCTION(Chardev_FBIO_WAITFORVSYNC);

static const zend_function_entry ext_functions[] = {
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "FBIOGET_VSCREENINFO"), zif_Chardev_FBIOGET_VSCREENINFO, arginfo_Chardev_FBIOGET_VSCREENINFO, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "FBIOGET_FSCREENINFO"), zif_Chardev_FBIOGET_FSCREENINFO, arginfo_Chardev_FBIOGET_FSCREENINFO, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "FBIOPAN_DISPLAY"), zif_Chardev_FBIOPAN_DISPLAY, arginfo_Chardev_FBIOPAN_DISPLAY, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "FBIOBLANK"), zif_Chardev_FBIOBLANK, arginfo_Chardev_FBIOBLANK, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("Chardev", "FBIO_WAITFORVSYNC"), zif_Chardev_FBIO_WAITFORVSYNC, arginfo_Chardev_FBIO_WAITFORVSYNC, 0, NULL, NULL)
	ZEND_FE_END
};

static void register_fb_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("Chardev\\FB_MAX", FB_MAX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_PACKED_PIXELS", FB_TYPE_PACKED_PIXELS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_PLANES", FB_TYPE_PLANES, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_INTERLEAVED_PLANES", FB_TYPE_INTERLEAVED_PLANES, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_TEXT", FB_TYPE_TEXT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_VGA_PLANES", FB_TYPE_VGA_PLANES, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_TYPE_FOURCC", FB_TYPE_FOURCC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_MDA", FB_AUX_TEXT_MDA, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_CGA", FB_AUX_TEXT_CGA, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_S3_MMIO", FB_AUX_TEXT_S3_MMIO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_MGA_STEP16", FB_AUX_TEXT_MGA_STEP16, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_MGA_STEP8", FB_AUX_TEXT_MGA_STEP8, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_GROUP", FB_AUX_TEXT_SVGA_GROUP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_MASK", FB_AUX_TEXT_SVGA_MASK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_STEP2", FB_AUX_TEXT_SVGA_STEP2, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_STEP4", FB_AUX_TEXT_SVGA_STEP4, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_STEP8", FB_AUX_TEXT_SVGA_STEP8, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_STEP16", FB_AUX_TEXT_SVGA_STEP16, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_TEXT_SVGA_LAST", FB_AUX_TEXT_SVGA_LAST, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_VGA_PLANES_VGA4", FB_AUX_VGA_PLANES_VGA4, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_VGA_PLANES_CFB4", FB_AUX_VGA_PLANES_CFB4, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_AUX_VGA_PLANES_CFB8", FB_AUX_VGA_PLANES_CFB8, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_MONO01", FB_VISUAL_MONO01, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_MONO10", FB_VISUAL_MONO10, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_TRUECOLOR", FB_VISUAL_TRUECOLOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_PSEUDOCOLOR", FB_VISUAL_PSEUDOCOLOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_DIRECTCOLOR", FB_VISUAL_DIRECTCOLOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_STATIC_PSEUDOCOLOR", FB_VISUAL_STATIC_PSEUDOCOLOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VISUAL_FOURCC", FB_VISUAL_FOURCC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NONE", FB_ACCEL_NONE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATARIBLITT", FB_ACCEL_ATARIBLITT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_AMIGABLITT", FB_ACCEL_AMIGABLITT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_S3_TRIO64", FB_ACCEL_S3_TRIO64, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NCR_77C32BLT", FB_ACCEL_NCR_77C32BLT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_S3_VIRGE", FB_ACCEL_S3_VIRGE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_MACH64GX", FB_ACCEL_ATI_MACH64GX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_DEC_TGA", FB_ACCEL_DEC_TGA, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_MACH64CT", FB_ACCEL_ATI_MACH64CT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_MACH64VT", FB_ACCEL_ATI_MACH64VT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_MACH64GT", FB_ACCEL_ATI_MACH64GT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_CREATOR", FB_ACCEL_SUN_CREATOR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_CGSIX", FB_ACCEL_SUN_CGSIX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_LEO", FB_ACCEL_SUN_LEO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_IMS_TWINTURBO", FB_ACCEL_IMS_TWINTURBO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_3DLABS_PERMEDIA2", FB_ACCEL_3DLABS_PERMEDIA2, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGA2064W", FB_ACCEL_MATROX_MGA2064W, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGA1064SG", FB_ACCEL_MATROX_MGA1064SG, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGA2164W", FB_ACCEL_MATROX_MGA2164W, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGA2164W_AGP", FB_ACCEL_MATROX_MGA2164W_AGP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGAG100", FB_ACCEL_MATROX_MGAG100, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGAG200", FB_ACCEL_MATROX_MGAG200, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_CG14", FB_ACCEL_SUN_CG14, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_BWTWO", FB_ACCEL_SUN_BWTWO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_CGTHREE", FB_ACCEL_SUN_CGTHREE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUN_TCX", FB_ACCEL_SUN_TCX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_MATROX_MGAG400", FB_ACCEL_MATROX_MGAG400, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV3", FB_ACCEL_NV3, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV4", FB_ACCEL_NV4, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV5", FB_ACCEL_NV5, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_CT_6555x", FB_ACCEL_CT_6555x, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_3DFX_BANSHEE", FB_ACCEL_3DFX_BANSHEE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_RAGE128", FB_ACCEL_ATI_RAGE128, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_IGS_CYBER2000", FB_ACCEL_IGS_CYBER2000, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_IGS_CYBER2010", FB_ACCEL_IGS_CYBER2010, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_IGS_CYBER5000", FB_ACCEL_IGS_CYBER5000, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SIS_GLAMOUR", FB_ACCEL_SIS_GLAMOUR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_3DLABS_PERMEDIA3", FB_ACCEL_3DLABS_PERMEDIA3, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_ATI_RADEON", FB_ACCEL_ATI_RADEON, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_I810", FB_ACCEL_I810, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SIS_GLAMOUR_2", FB_ACCEL_SIS_GLAMOUR_2, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SIS_XABRE", FB_ACCEL_SIS_XABRE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_I830", FB_ACCEL_I830, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV_10", FB_ACCEL_NV_10, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV_20", FB_ACCEL_NV_20, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV_30", FB_ACCEL_NV_30, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NV_40", FB_ACCEL_NV_40, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_XGI_VOLARI_V", FB_ACCEL_XGI_VOLARI_V, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_XGI_VOLARI_Z", FB_ACCEL_XGI_VOLARI_Z, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_OMAP1610", FB_ACCEL_OMAP1610, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_TRIDENT_TGUI", FB_ACCEL_TRIDENT_TGUI, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_TRIDENT_3DIMAGE", FB_ACCEL_TRIDENT_3DIMAGE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_TRIDENT_BLADE3D", FB_ACCEL_TRIDENT_BLADE3D, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_TRIDENT_BLADEXP", FB_ACCEL_TRIDENT_BLADEXP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_CIRRUS_ALPINE", FB_ACCEL_CIRRUS_ALPINE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2070", FB_ACCEL_NEOMAGIC_NM2070, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2090", FB_ACCEL_NEOMAGIC_NM2090, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2093", FB_ACCEL_NEOMAGIC_NM2093, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2097", FB_ACCEL_NEOMAGIC_NM2097, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2160", FB_ACCEL_NEOMAGIC_NM2160, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2200", FB_ACCEL_NEOMAGIC_NM2200, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2230", FB_ACCEL_NEOMAGIC_NM2230, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2360", FB_ACCEL_NEOMAGIC_NM2360, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_NEOMAGIC_NM2380", FB_ACCEL_NEOMAGIC_NM2380, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PXA3XX", FB_ACCEL_PXA3XX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE4", FB_ACCEL_SAVAGE4, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE3D", FB_ACCEL_SAVAGE3D, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE3D_MV", FB_ACCEL_SAVAGE3D_MV, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE2000", FB_ACCEL_SAVAGE2000, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE_MX_MV", FB_ACCEL_SAVAGE_MX_MV, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE_MX", FB_ACCEL_SAVAGE_MX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE_IX_MV", FB_ACCEL_SAVAGE_IX_MV, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SAVAGE_IX", FB_ACCEL_SAVAGE_IX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PROSAVAGE_PM", FB_ACCEL_PROSAVAGE_PM, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PROSAVAGE_KM", FB_ACCEL_PROSAVAGE_KM, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_S3TWISTER_P", FB_ACCEL_S3TWISTER_P, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_S3TWISTER_K", FB_ACCEL_S3TWISTER_K, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_SUPERSAVAGE", FB_ACCEL_SUPERSAVAGE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PROSAVAGE_DDR", FB_ACCEL_PROSAVAGE_DDR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PROSAVAGE_DDRK", FB_ACCEL_PROSAVAGE_DDRK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCEL_PUV3_UNIGFX", FB_ACCEL_PUV3_UNIGFX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CAP_FOURCC", FB_CAP_FOURCC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_NONSTD_HAM", FB_NONSTD_HAM, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_NONSTD_REV_PIX_IN_B", FB_NONSTD_REV_PIX_IN_B, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_NOW", FB_ACTIVATE_NOW, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_NXTOPEN", FB_ACTIVATE_NXTOPEN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_TEST", FB_ACTIVATE_TEST, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_MASK", FB_ACTIVATE_MASK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_VBL", FB_ACTIVATE_VBL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CHANGE_CMAP_VBL", FB_CHANGE_CMAP_VBL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_ALL", FB_ACTIVATE_ALL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_FORCE", FB_ACTIVATE_FORCE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_INV_MODE", FB_ACTIVATE_INV_MODE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACTIVATE_KD_TEXT", FB_ACTIVATE_KD_TEXT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ACCELF_TEXT", FB_ACCELF_TEXT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_HOR_HIGH_ACT", FB_SYNC_HOR_HIGH_ACT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_VERT_HIGH_ACT", FB_SYNC_VERT_HIGH_ACT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_EXT", FB_SYNC_EXT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_COMP_HIGH_ACT", FB_SYNC_COMP_HIGH_ACT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_BROADCAST", FB_SYNC_BROADCAST, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_SYNC_ON_GREEN", FB_SYNC_ON_GREEN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_NONINTERLACED", FB_VMODE_NONINTERLACED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_INTERLACED", FB_VMODE_INTERLACED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_DOUBLE", FB_VMODE_DOUBLE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_ODD_FLD_FIRST", FB_VMODE_ODD_FLD_FIRST, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_MASK", FB_VMODE_MASK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_YWRAP", FB_VMODE_YWRAP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_SMOOTH_XPAN", FB_VMODE_SMOOTH_XPAN, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VMODE_CONUPDATE", FB_VMODE_CONUPDATE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ROTATE_UR", FB_ROTATE_UR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ROTATE_CW", FB_ROTATE_CW, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ROTATE_UD", FB_ROTATE_UD, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_ROTATE_CCW", FB_ROTATE_CCW, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_VBLANKING", FB_VBLANK_VBLANKING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HBLANKING", FB_VBLANK_HBLANKING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_VBLANK", FB_VBLANK_HAVE_VBLANK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_HBLANK", FB_VBLANK_HAVE_HBLANK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_COUNT", FB_VBLANK_HAVE_COUNT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_VCOUNT", FB_VBLANK_HAVE_VCOUNT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_HCOUNT", FB_VBLANK_HAVE_HCOUNT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_VSYNCING", FB_VBLANK_VSYNCING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_VBLANK_HAVE_VSYNC", FB_VBLANK_HAVE_VSYNC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETIMAGE", FB_CUR_SETIMAGE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETPOS", FB_CUR_SETPOS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETHOT", FB_CUR_SETHOT, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETCMAP", FB_CUR_SETCMAP, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETSHAPE", FB_CUR_SETSHAPE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETSIZE", FB_CUR_SETSIZE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_CUR_SETALL", FB_CUR_SETALL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BACKLIGHT_LEVELS", FB_BACKLIGHT_LEVELS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BACKLIGHT_MAX", FB_BACKLIGHT_MAX, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BLANK_UNBLANK", FB_BLANK_UNBLANK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BLANK_NORMAL", FB_BLANK_NORMAL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BLANK_VSYNC_SUSPEND", FB_BLANK_VSYNC_SUSPEND, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BLANK_HSYNC_SUSPEND", FB_BLANK_HSYNC_SUSPEND, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("Chardev\\FB_BLANK_POWERDOWN", FB_BLANK_POWERDOWN, CONST_PERSISTENT);
}

static zend_class_entry *register_class_Chardev_fb_bitfield(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Chardev", "fb_bitfield", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_offset_default_value;
	ZVAL_LONG(&property_offset_default_value, 0);
	zend_string *property_offset_name = zend_string_init("offset", sizeof("offset") - 1, 1);
	zend_declare_typed_property(class_entry, property_offset_name, &property_offset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_offset_name);

	zval property_length_default_value;
	ZVAL_LONG(&property_length_default_value, 0);
	zend_string *property_length_name = zend_string_init("length", sizeof("length") - 1, 1);
	zend_declare_typed_property(class_entry, property_length_name, &property_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_length_name);

	zval property_msb_right_default_value;
	ZVAL_LONG(&property_msb_right_default_value, 0);
	zend_string *property_msb_right_name = zend_string_init("msb_right", sizeof("msb_right") - 1, 1);
	zend_declare_typed_property(class_entry, property_msb_right_name, &property_msb_right_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_msb_right_name);

	return class_entry;
}

static zend_class_entry *register_class_Chardev_fb_fix_screeninfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Chardev", "fb_fix_screeninfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_id_default_value;
	ZVAL_EMPTY_STRING(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, 1);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release(property_id_name);

	zval property_smem_start_default_value;
	ZVAL_LONG(&property_smem_start_default_value, 0);
	zend_string *property_smem_start_name = zend_string_init("smem_start", sizeof("smem_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_smem_start_name, &property_smem_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_smem_start_name);

	zval property_smem_len_default_value;
	ZVAL_LONG(&property_smem_len_default_value, 0);
	zend_string *property_smem_len_name = zend_string_init("smem_len", sizeof("smem_len") - 1, 1);
	zend_declare_typed_property(class_entry, property_smem_len_name, &property_smem_len_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_smem_len_name);

	zval property_type_default_value;
	ZVAL_LONG(&property_type_default_value, 0);
	zend_string *property_type_name = zend_string_init("type", sizeof("type") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_name, &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_name);

	zval property_type_aux_default_value;
	ZVAL_LONG(&property_type_aux_default_value, 0);
	zend_string *property_type_aux_name = zend_string_init("type_aux", sizeof("type_aux") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_aux_name, &property_type_aux_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_aux_name);

	zval property_visual_default_value;
	ZVAL_LONG(&property_visual_default_value, 0);
	zend_string *property_visual_name = zend_string_init("visual", sizeof("visual") - 1, 1);
	zend_declare_typed_property(class_entry, property_visual_name, &property_visual_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_visual_name);

	zval property_xpanstep_default_value;
	ZVAL_LONG(&property_xpanstep_default_value, 0);
	zend_string *property_xpanstep_name = zend_string_init("xpanstep", sizeof("xpanstep") - 1, 1);
	zend_declare_typed_property(class_entry, property_xpanstep_name, &property_xpanstep_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_xpanstep_name);

	zval property_ypanstep_default_value;
	ZVAL_LONG(&property_ypanstep_default_value, 0);
	zend_string *property_ypanstep_name = zend_string_init("ypanstep", sizeof("ypanstep") - 1, 1);
	zend_declare_typed_property(class_entry, property_ypanstep_name, &property_ypanstep_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ypanstep_name);

	zval property_ywrapstep_default_value;
	ZVAL_LONG(&property_ywrapstep_default_value, 0);
	zend_string *property_ywrapstep_name = zend_string_init("ywrapstep", sizeof("ywrapstep") - 1, 1);
	zend_declare_typed_property(class_entry, property_ywrapstep_name, &property_ywrapstep_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ywrapstep_name);

	zval property_line_length_default_value;
	ZVAL_LONG(&property_line_length_default_value, 0);
	zend_string *property_line_length_name = zend_string_init("line_length", sizeof("line_length") - 1, 1);
	zend_declare_typed_property(class_entry, property_line_length_name, &property_line_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_line_length_name);

	zval property_mmio_start_default_value;
	ZVAL_LONG(&property_mmio_start_default_value, 0);
	zend_string *property_mmio_start_name = zend_string_init("mmio_start", sizeof("mmio_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_mmio_start_name, &property_mmio_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_mmio_start_name);

	zval property_mmio_len_default_value;
	ZVAL_LONG(&property_mmio_len_default_value, 0);
	zend_string *property_mmio_len_name = zend_string_init("mmio_len", sizeof("mmio_len") - 1, 1);
	zend_declare_typed_property(class_entry, property_mmio_len_name, &property_mmio_len_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_mmio_len_name);

	zval property_accel_default_value;
	ZVAL_LONG(&property_accel_default_value, 0);
	zend_string *property_accel_name = zend_string_init("accel", sizeof("accel") - 1, 1);
	zend_declare_typed_property(class_entry, property_accel_name, &property_accel_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_accel_name);

	zval property_capabilities_default_value;
	ZVAL_LONG(&property_capabilities_default_value, 0);
	zend_string *property_capabilities_name = zend_string_init("capabilities", sizeof("capabilities") - 1, 1);
	zend_declare_typed_property(class_entry, property_capabilities_name, &property_capabilities_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_capabilities_name);

	return class_entry;
}

static zend_class_entry *register_class_Chardev_fb_var_screeninfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "Chardev", "fb_var_screeninfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	zval property_xres_default_value;
	ZVAL_LONG(&property_xres_default_value, 0);
	zend_string *property_xres_name = zend_string_init("xres", sizeof("xres") - 1, 1);
	zend_declare_typed_property(class_entry, property_xres_name, &property_xres_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_xres_name);

	zval property_yres_default_value;
	ZVAL_LONG(&property_yres_default_value, 0);
	zend_string *property_yres_name = zend_string_init("yres", sizeof("yres") - 1, 1);
	zend_declare_typed_property(class_entry, property_yres_name, &property_yres_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_yres_name);

	zval property_xres_virtual_default_value;
	ZVAL_LONG(&property_xres_virtual_default_value, 0);
	zend_string *property_xres_virtual_name = zend_string_init("xres_virtual", sizeof("xres_virtual") - 1, 1);
	zend_declare_typed_property(class_entry, property_xres_virtual_name, &property_xres_virtual_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_xres_virtual_name);

	zval property_yres_virtual_default_value;
	ZVAL_LONG(&property_yres_virtual_default_value, 0);
	zend_string *property_yres_virtual_name = zend_string_init("yres_virtual", sizeof("yres_virtual") - 1, 1);
	zend_declare_typed_property(class_entry, property_yres_virtual_name, &property_yres_virtual_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_yres_virtual_name);

	zval property_xoffset_default_value;
	ZVAL_LONG(&property_xoffset_default_value, 0);
	zend_string *property_xoffset_name = zend_string_init("xoffset", sizeof("xoffset") - 1, 1);
	zend_declare_typed_property(class_entry, property_xoffset_name, &property_xoffset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_xoffset_name);

	zval property_yoffset_default_value;
	ZVAL_LONG(&property_yoffset_default_value, 0);
	zend_string *property_yoffset_name = zend_string_init("yoffset", sizeof("yoffset") - 1, 1);
	zend_declare_typed_property(class_entry, property_yoffset_name, &property_yoffset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_yoffset_name);

	zval property_bits_per_pixel_default_value;
	ZVAL_LONG(&property_bits_per_pixel_default_value, 0);
	zend_string *property_bits_per_pixel_name = zend_string_init("bits_per_pixel", sizeof("bits_per_pixel") - 1, 1);
	zend_declare_typed_property(class_entry, property_bits_per_pixel_name, &property_bits_per_pixel_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bits_per_pixel_name);

	zval property_grayscale_default_value;
	ZVAL_LONG(&property_grayscale_default_value, 0);
	zend_string *property_grayscale_name = zend_string_init("grayscale", sizeof("grayscale") - 1, 1);
	zend_declare_typed_property(class_entry, property_grayscale_name, &property_grayscale_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_grayscale_name);

	zval property_red_default_value;
	ZVAL_UNDEF(&property_red_default_value);
	zend_string *property_red_name = zend_string_init("red", sizeof("red") - 1, 1);
	zend_string *property_red_class_Chardev_fb_bitfield = zend_string_init("Chardev\\fb_bitfield", sizeof("Chardev\\fb_bitfield")-1, 1);
	zend_declare_typed_property(class_entry, property_red_name, &property_red_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_red_class_Chardev_fb_bitfield, 0, 0));
	zend_string_release(property_red_name);

	zval property_green_default_value;
	ZVAL_UNDEF(&property_green_default_value);
	zend_string *property_green_name = zend_string_init("green", sizeof("green") - 1, 1);
	zend_string *property_green_class_Chardev_fb_bitfield = zend_string_init("Chardev\\fb_bitfield", sizeof("Chardev\\fb_bitfield")-1, 1);
	zend_declare_typed_property(class_entry, property_green_name, &property_green_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_green_class_Chardev_fb_bitfield, 0, 0));
	zend_string_release(property_green_name);

	zval property_blue_default_value;
	ZVAL_UNDEF(&property_blue_default_value);
	zend_string *property_blue_name = zend_string_init("blue", sizeof("blue") - 1, 1);
	zend_string *property_blue_class_Chardev_fb_bitfield = zend_string_init("Chardev\\fb_bitfield", sizeof("Chardev\\fb_bitfield")-1, 1);
	zend_declare_typed_property(class_entry, property_blue_name, &property_blue_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_blue_class_Chardev_fb_bitfield, 0, 0));
	zend_string_release(property_blue_name);

	zval property_transp_default_value;
	ZVAL_UNDEF(&property_transp_default_value);
	zend_string *property_transp_name = zend_string_init("transp", sizeof("transp") - 1, 1);
	zend_string *property_transp_class_Chardev_fb_bitfield = zend_string_init("Chardev\\fb_bitfield", sizeof("Chardev\\fb_bitfield")-1, 1);
	zend_declare_typed_property(class_entry, property_transp_name, &property_transp_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_transp_class_Chardev_fb_bitfield, 0, 0));
	zend_string_release(property_transp_name);

	zval property_nonstd_default_value;
	ZVAL_LONG(&property_nonstd_default_value, 0);
	zend_string *property_nonstd_name = zend_string_init("nonstd", sizeof("nonstd") - 1, 1);
	zend_declare_typed_property(class_entry, property_nonstd_name, &property_nonstd_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_nonstd_name);

	zval property_activate_default_value;
	ZVAL_LONG(&property_activate_default_value, 0);
	zend_string *property_activate_name = zend_string_init("activate", sizeof("activate") - 1, 1);
	zend_declare_typed_property(class_entry, property_activate_name, &property_activate_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_activate_name);

	zval property_height_default_value;
	ZVAL_LONG(&property_height_default_value, 0);
	zend_string *property_height_name = zend_string_init("height", sizeof("height") - 1, 1);
	zend_declare_typed_property(class_entry, property_height_name, &property_height_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_height_name);

	zval property_width_default_value;
	ZVAL_LONG(&property_width_default_value, 0);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_accel_flags_default_value;
	ZVAL_LONG(&property_accel_flags_default_value, 0);
	zend_string *property_accel_flags_name = zend_string_init("accel_flags", sizeof("accel_flags") - 1, 1);
	zend_declare_typed_property(class_entry, property_accel_flags_name, &property_accel_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_accel_flags_name);

	zval property_pixclock_default_value;
	ZVAL_LONG(&property_pixclock_default_value, 0);
	zend_string *property_pixclock_name = zend_string_init("pixclock", sizeof("pixclock") - 1, 1);
	zend_declare_typed_property(class_entry, property_pixclock_name, &property_pixclock_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_pixclock_name);

	zval property_left_margin_default_value;
	ZVAL_LONG(&property_left_margin_default_value, 0);
	zend_string *property_left_margin_name = zend_string_init("left_margin", sizeof("left_margin") - 1, 1);
	zend_declare_typed_property(class_entry, property_left_margin_name, &property_left_margin_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_left_margin_name);

	zval property_right_margin_default_value;
	ZVAL_LONG(&property_right_margin_default_value, 0);
	zend_string *property_right_margin_name = zend_string_init("right_margin", sizeof("right_margin") - 1, 1);
	zend_declare_typed_property(class_entry, property_right_margin_name, &property_right_margin_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_right_margin_name);

	zval property_upper_margin_default_value;
	ZVAL_LONG(&property_upper_margin_default_value, 0);
	zend_string *property_upper_margin_name = zend_string_init("upper_margin", sizeof("upper_margin") - 1, 1);
	zend_declare_typed_property(class_entry, property_upper_margin_name, &property_upper_margin_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_upper_margin_name);

	zval property_lower_margin_default_value;
	ZVAL_LONG(&property_lower_margin_default_value, 0);
	zend_string *property_lower_margin_name = zend_string_init("lower_margin", sizeof("lower_margin") - 1, 1);
	zend_declare_typed_property(class_entry, property_lower_margin_name, &property_lower_margin_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_lower_margin_name);

	zval property_hsync_len_default_value;
	ZVAL_LONG(&property_hsync_len_default_value, 0);
	zend_string *property_hsync_len_name = zend_string_init("hsync_len", sizeof("hsync_len") - 1, 1);
	zend_declare_typed_property(class_entry, property_hsync_len_name, &property_hsync_len_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_hsync_len_name);

	zval property_vsync_len_default_value;
	ZVAL_LONG(&property_vsync_len_default_value, 0);
	zend_string *property_vsync_len_name = zend_string_init("vsync_len", sizeof("vsync_len") - 1, 1);
	zend_declare_typed_property(class_entry, property_vsync_len_name, &property_vsync_len_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vsync_len_name);

	zval property_sync_default_value;
	ZVAL_LONG(&property_sync_default_value, 0);
	zend_string *property_sync_name = zend_string_init("sync", sizeof("sync") - 1, 1);
	zend_declare_typed_property(class_entry, property_sync_name, &property_sync_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_sync_name);

	zval property_vmode_default_value;
	ZVAL_LONG(&property_vmode_default_value, 0);
	zend_string *property_vmode_name = zend_string_init("vmode", sizeof("vmode") - 1, 1);
	zend_declare_typed_property(class_entry, property_vmode_name, &property_vmode_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_vmode_name);

	zval property_rotate_default_value;
	ZVAL_LONG(&property_rotate_default_value, 0);
	zend_string *property_rotate_name = zend_string_init("rotate", sizeof("rotate") - 1, 1);
	zend_declare_typed_property(class_entry, property_rotate_name, &property_rotate_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_rotate_name);

	zval property_colorspace_default_value;
	ZVAL_LONG(&property_colorspace_default_value, 0);
	zend_string *property_colorspace_name = zend_string_init("colorspace", sizeof("colorspace") - 1, 1);
	zend_declare_typed_property(class_entry, property_colorspace_name, &property_colorspace_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_colorspace_name);

	return class_entry;
}
