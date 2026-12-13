//If you're wondering how I got this:
//Ghidra and https://xdaforums.com/t/guide-mtk-arm-only-how-to-reverse-lcm-driver.4223027/

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused"

#include "lcm_drv.h"
//#include "gpio_const.h"


// ---------------------------------------------------------------------------
//  Local Constants
// ---------------------------------------------------------------------------

#define FRAME_WIDTH  										(480)
#define FRAME_HEIGHT 										(960)
#define LCM_ID											(0x9161)

#define REGFLAG_DELAY             							0xFFE
#define REGFLAG_END_OF_TABLE      							0xFFD   // END OF REGISTERS MARKER

#define LCM_DSI_CMD_MODE									0

//#define LCM_DEBUG
#if defined(BUILD_LK)
#if defined(BUILD_LK)
#define LCM_LOG(fmt, args...)    printf(fmt, ##args)
#else
#define LCM_LOG(fmt, args...)    printk(fmt, ##args)
#endif
#else
#define LCM_LOG(fmt, args...)	 printk(fmt, ##args)
#endif

#ifndef TRUE
#define   TRUE     1
#endif

#ifndef FALSE
#define   FALSE    0
#endif
// ---------------------------------------------------------------------------
//  Local Variables
// ---------------------------------------------------------------------------

static struct LCM_UTIL_FUNCS lcm_util = {0};

#define SET_RESET_PIN(v)    (lcm_util.set_reset_pin((v)))
#define SET_RESET_PIN(v)    (lcm_util.set_reset_pin((v)))
#define SET_GPIO_OUT(n, v)  (lcm_util.set_gpio_out((n), (v)))

#define UDELAY(n) 											(lcm_util.udelay(n))
#define MDELAY(n) 											(lcm_util.mdelay(n))


// ---------------------------------------------------------------------------
//  Local Functions
// ---------------------------------------------------------------------------

#define dsi_set_cmdq_V2(cmd, count, ppara, force_update)	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)
#define dsi_set_cmdq(pdata, queue_size, force_update)		lcm_util.dsi_set_cmdq(pdata, queue_size, force_update)
#define wrtie_cmd(cmd)										lcm_util.dsi_write_cmd(cmd)
#define write_regs(addr, pdata, byte_nums)					lcm_util.dsi_write_regs(addr, pdata, byte_nums)
#define read_reg											lcm_util.dsi_read_reg()
#define read_reg_v2(cmd, buffer, buffer_size)				lcm_util.dsi_dcs_read_lcm_reg_v2(cmd, buffer, buffer_size)

struct LCM_setting_table {
	unsigned cmd;
	unsigned char count;
	unsigned char para_list[123];
};


static struct LCM_setting_table lcm_initialization_setting[] = {
	//init settings 2
	{0xdf, 0x03, {0x91,0x62,0xf3}},
	{0xb7, 0x06, {0x00,0xec,0x26,0x00,0x80,0x1c}},
	{0xbb, 0x0b, {0x5a,0x1f,0xb2,0xb2,0xb2,0xc0,0xd0,0x40,0x50,0x50,0x50}},
	{0xbc, 0x02, {0x73,0x14}},
	{0xb9, 0x04, {0x23,0x03,0x02,0x77}},
	{0xc3, 0x0e, {0x74,0x04,0x08,0x0c,0x00,0x0c,0x0c,0x0c,0x0c,0x00,0x0c,0x82,0x08,0x82}},
	{0xc4, 0x05, {0x10,0xe0,0x92,0x0e,0x0c}},
	{0xc8, 0x26, {0x77,0x70,0x68,0x62,0x66,0x5c,0x67,0x56,0x72,0x73,0x6b,0x79,0x64,0x6f,0x65,0x63,0x52,0x39,0x10,0x77,0x70,0x68,0x62,0x66,0x5c,0x67,0x56,0x72,0x73,0x6b,0x79,0x64,0x6f,0x65,0x63,0x52,0x39,0x10}},
	{0xd0, 0x10, {0x1e,0x1e,0x04,0x06,0x00,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f}},
	{0xd1, 0x10, {0x1e,0x1e,0x05,0x07,0x01,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f}},
	{0xd2, 0x10, {0x1f,0x1e,0x07,0x05,0x01,0x1e,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f}},
	{0xd3, 0x10, {0x1f,0x1e,0x06,0x04,0x00,0x1e,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f}},
	{0xd4, 0x1d, {0x10,0x00,0x00,0x03,0x60,0x08,0x10,0x00,0x00,0x06,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x31,0x0a,0x06,0x70,0x08,0x25,0x00,0x63,0x01,0x00}},
	{0xd5, 0x28, {0x20,0x08,0x80,0x06,0x04,0x00,0x00,0x06,0x00,0x00,0x06,0x60,0x00,0x00,0x00,0x00,0x33,0x2f,0x00,0x60,0x1f,0x00,0x00,0x00,0x03,0x7b,0x06,0x10,0x00,0x00,0x0f,0x4f,0x00,0x10,0x1f,0x3f,0x00,0x00,0x00,0x00}},
	{0xde, 0x01, {0x02}},
	{0xc1, 0x01, {0x71}},
	{0xde, 0x01, {0x00}},
	{0x35, 0x00, {}},
	{0x11, 0x00, {}},
	{REGFLAG_DELAY, 120, {}},
	{0x29, 0x00, {}},
	{REGFLAG_DELAY, 10, {}},
	{REGFLAG_END_OF_TABLE, 0x00, {}}
};

static struct LCM_setting_table lcm_sleep_out_setting[] = {
	// Sleep Out
	{0x11, 1, {0x00}},
	{REGFLAG_DELAY, 200, {}},

	// Display ON
	{0x29, 1, {0x00}},
	{REGFLAG_DELAY, 50, {}},
	{REGFLAG_END_OF_TABLE, 0x00, {}}
};

static struct LCM_setting_table lcm_deep_sleep_mode_in_setting[] = {
	//0
	{0x28, 0x00, {}},
	//1
	{REGFLAG_DELAY, 0x14, {}},
	//2
	{0x10, 0x00, {}},
	//3
	{REGFLAG_DELAY, 0x78, {}},
	//4
	{REGFLAG_END_OF_TABLE, 0x00, {}}
};

static struct LCM_setting_table lcm_backlight_level_setting[] = {
	{0x51, 1, {0xFF}},
	{0x53, 1, {0x24}},
	{REGFLAG_END_OF_TABLE, 0x00, {}}
};

static void push_table(struct LCM_setting_table *table, unsigned int count, unsigned char force_update)
{
	unsigned int i;

	for(i = 0; i < count; i++) {

		unsigned int cmd;
		cmd = table[i].cmd;

		switch (cmd) {

			case REGFLAG_DELAY :
				MDELAY(table[i].count);
				break;

			case REGFLAG_END_OF_TABLE :
				break;

			default:
				dsi_set_cmdq_V2(cmd, table[i].count, table[i].para_list, force_update);
		}
	}

}


// ---------------------------------------------------------------------------
//  LCM Driver Implementations
// ---------------------------------------------------------------------------

static void lcm_set_util_funcs(const struct LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(struct LCM_UTIL_FUNCS));
}


static void lcm_get_params(struct LCM_PARAMS *params)
{
	//I wonder if not having memset in here was the issue.
	memset(params,0,sizeof(struct LCM_PARAMS));
	params->dsi.packet_size = 256;
	//Yeah that would make useless vertical lines on the LCD. Thanks Ghidra!
	//params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888|LCM_DSI_FORMAT_RGB666;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dbi.te_mode = LCM_DBI_TE_MODE_VSYNC_ONLY;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dbi.te_edge_polarity = LCM_POLARITY_RISING;
	params->width = 480;
	params->dsi.horizontal_active_pixel = 480;
	params->height = 960;
	params->dsi.vertical_active_line = 960;
	params->dsi.LANE_NUM = LCM_TWO_LANE;
	params->dsi.mode = SYNC_EVENT_VDO_MODE;
	params->type = LCM_TYPE_DSI;
	params->dsi.vertical_frontporch = 16;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.intermediat_buffer_num = 2;

	//Params 3
	params->dsi.PLL_CLOCK = 185;
	params->dsi.horizontal_sync_active = 10;
	params->dsi.horizontal_backporch = 40;
	params->dsi.horizontal_frontporch = 40;
	params->dsi.vertical_sync_active = 2;
	params->dsi.vertical_backporch = 9;
}

static void lcm_init(void){
	printk("xingbangda_jd9161z_fwvgap_dsi_vdo_boe545: LCD Init.\n");
	SET_RESET_PIN(1);
	MDELAY(50);
	SET_RESET_PIN(0);
	MDELAY(20);
	SET_RESET_PIN(1);
	MDELAY(150);
	push_table(lcm_initialization_setting, sizeof(lcm_initialization_setting) / sizeof(struct LCM_setting_table), 1);
}

static void lcm_suspend(void)
{
	printk("xingbangda_jd9161z_fwvgap_dsi_vdo_boe545: LCD Suspend.\n");
	push_table(lcm_deep_sleep_mode_in_setting, sizeof(lcm_deep_sleep_mode_in_setting) / sizeof(struct LCM_setting_table), 1);
	SET_RESET_PIN(1);
	MDELAY(10);
	SET_RESET_PIN(0);
	MDELAY(50);

}


static void lcm_resume(void)
{
	printk("xingbangda_jd9161z_fwvgap_dsi_vdo_boe545: LCD Resume.\n");
	lcm_init();
}

static void lcm_setpwm(unsigned int divider)
{
	// TBD
}

static unsigned int lcm_compare_id(void)
{
	printk("xingbangda_jd9161z_fwvgap_dsi_vdo_boe545: LCD ID Check.\n");
	//I'm doing this the lazy way.
	return 1;
}

struct LCM_DRIVER xingbangda_jd9161z_fwvgap_dsi_vdo_boe545_lcm_drv=
{
	.name		= "xingbangda_jd9161z_fwvgap_dsi_vdo_boe545",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params     = lcm_get_params,
	.init           = lcm_init,
	.suspend        = lcm_suspend,
	.resume         = lcm_resume,
	.compare_id     = lcm_compare_id,
};

#pragma clang diagnostic pop
