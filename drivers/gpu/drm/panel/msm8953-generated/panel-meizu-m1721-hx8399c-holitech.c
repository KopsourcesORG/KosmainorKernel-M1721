// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2027 postmarketOS m1721 port
// Generated with linux-mdss-dsi-panel-driver-generator from vendor device tree:
//   Copyright (c) 2013, The Linux Foundation. All rights reserved.

#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/regulator/consumer.h>

#include <video/mipi_display.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

struct hx8399c_holitech {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct regulator_bulk_data *supplies;
	struct gpio_desc *reset_gpio;
};

static const struct regulator_bulk_data hx8399c_holitech_supplies[] = {
	{ .supply = "vsp" },
	{ .supply = "vsn" },
};

static inline
struct hx8399c_holitech *to_hx8399c_holitech(struct drm_panel *panel)
{
	return container_of_const(panel, struct hx8399c_holitech, panel);
}

static void hx8399c_holitech_reset(struct hx8399c_holitech *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(2000, 3000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(5000, 6000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(50);
}

static int hx8399c_holitech_on(struct hx8399c_holitech *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb9, 0xff, 0x83, 0x99);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xba, 0x63, 0x23);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb1,
				     0x02, 0x04, 0x6a, 0x8a, 0x01, 0x32, 0x33,
				     0x11, 0x11, 0x53, 0x48, 0x56, 0x73, 0x02,
				     0x02);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb2,
				     0x00, 0x80, 0x80, 0xae, 0x05, 0x07, 0x5a,
				     0x11, 0x10, 0x10, 0x00, 0x1f, 0x70, 0x03,
				     0xc4);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb4,
				     0x00, 0xff, 0x00, 0xac, 0x00, 0x9c, 0x00,
				     0x00, 0x08, 0x00, 0x00, 0x02, 0x00, 0x24,
				     0x02, 0x07, 0x09, 0x21, 0x03, 0x00, 0x00,
				     0x04, 0xa4, 0x88, 0x00, 0xac, 0x00, 0x9c,
				     0x00, 0x00, 0x08, 0x00, 0x00, 0x02, 0x00,
				     0x24, 0x02, 0x07, 0x09, 0x00, 0x00, 0x04,
				     0xa4, 0x81);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd3,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				     0x00, 0x32, 0x10, 0x05, 0x00, 0x05, 0x00,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				     0x00, 0x00, 0x01, 0x00, 0x07, 0x07, 0x03,
				     0x00, 0x00, 0x00, 0x05, 0x40);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd5,
				     0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x00,
				     0x00, 0x00, 0x00, 0x19, 0x00, 0x18, 0x18,
				     0x20, 0x21, 0x00, 0x18, 0x00, 0x19, 0x00,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x31, 0x31,
				     0x30, 0x30, 0x2f, 0x2f);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd6,
				     0x40, 0x40, 0x03, 0x02, 0x01, 0x00, 0x40,
				     0x40, 0x40, 0x40, 0x18, 0x40, 0x19, 0x18,
				     0x21, 0x20, 0x40, 0x18, 0x40, 0x19, 0x40,
				     0x40, 0x40, 0x40, 0x40, 0x40, 0x31, 0x31,
				     0x30, 0x30, 0x2f, 0x2f);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd8,
				     0x28, 0x2a, 0x00, 0x2a, 0x28, 0x0e, 0xb0,
				     0x2a, 0x28, 0x2a, 0x00, 0x2a, 0x28, 0x0a,
				     0xa0, 0x2a);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xbd, 0x01);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd8,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				     0x00, 0x28, 0x2a, 0x00, 0x2a, 0x28, 0x0a,
				     0xe0, 0x2a);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xbd, 0x02);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd8,
				     0x28, 0x2a, 0x00, 0x2a, 0x28, 0x0a, 0xe0,
				     0x2a);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xbd, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xe0,
				     0x01, 0x20, 0x2c, 0x26, 0x51, 0x5a, 0x65,
				     0x5f, 0x67, 0x73, 0x78, 0x7d, 0x81, 0x89,
				     0x8f, 0x92, 0x97, 0x9c, 0x9f, 0xa4, 0x96,
				     0xa4, 0xa5, 0x55, 0x51, 0x5d, 0x69, 0x01,
				     0x20, 0x2c, 0x26, 0x51, 0x5a, 0x65, 0x5f,
				     0x67, 0x73, 0x78, 0x7d, 0x81, 0x89, 0x8f,
				     0x92, 0x97, 0x9c, 0x9f, 0xa4, 0x96, 0xa4,
				     0xa5, 0x55, 0x51, 0x5d, 0x69);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xcc, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd2, 0x22);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb6, 0x13, 0x13);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, MIPI_DCS_SET_ADDRESS_MODE, 0x01);
	mipi_dsi_dcs_set_tear_on_multi(&dsi_ctx, MIPI_DSI_DCS_TEAR_MODE_VBLANK);
	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 20);

	return dsi_ctx.accum_err;
}

static int hx8399c_holitech_off(struct hx8399c_holitech *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb9, 0xff, 0x83, 0x99);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);
	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xb1, 0x00);
	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 48);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x4f);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);

	return dsi_ctx.accum_err;
}

static int hx8399c_holitech_prepare(struct drm_panel *panel)
{
	struct hx8399c_holitech *ctx = to_hx8399c_holitech(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = regulator_bulk_enable(ARRAY_SIZE(hx8399c_holitech_supplies), ctx->supplies);
	if (ret < 0) {
		dev_err(dev, "Failed to enable regulators: %d\n", ret);
		return ret;
	}

	hx8399c_holitech_reset(ctx);

	ret = hx8399c_holitech_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		regulator_bulk_disable(ARRAY_SIZE(hx8399c_holitech_supplies), ctx->supplies);
		return ret;
	}

	return 0;
}

static int hx8399c_holitech_unprepare(struct drm_panel *panel)
{
	struct hx8399c_holitech *ctx = to_hx8399c_holitech(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = hx8399c_holitech_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	regulator_bulk_disable(ARRAY_SIZE(hx8399c_holitech_supplies), ctx->supplies);

	return 0;
}

static const struct drm_display_mode hx8399c_holitech_mode = {
	.clock = (1080 + 30 + 8 + 60) * (1920 + 10 + 4 + 3) * 60 / 1000,
	.hdisplay = 1080,
	.hsync_start = 1080 + 30,
	.hsync_end = 1080 + 30 + 8,
	.htotal = 1080 + 30 + 8 + 60,
	.vdisplay = 1920,
	.vsync_start = 1920 + 10,
	.vsync_end = 1920 + 10 + 4,
	.vtotal = 1920 + 10 + 4 + 3,
	.width_mm = 68,
	.height_mm = 121,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int hx8399c_holitech_get_modes(struct drm_panel *panel,
				      struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &hx8399c_holitech_mode);
}

static const struct drm_panel_funcs hx8399c_holitech_panel_funcs = {
	.prepare = hx8399c_holitech_prepare,
	.unprepare = hx8399c_holitech_unprepare,
	.get_modes = hx8399c_holitech_get_modes,
};

static int hx8399c_holitech_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct hx8399c_holitech *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct hx8399c_holitech, panel,
				   &hx8399c_holitech_panel_funcs,
				   DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ret = devm_regulator_bulk_get_const(dev,
					    ARRAY_SIZE(hx8399c_holitech_supplies),
					    hx8399c_holitech_supplies,
					    &ctx->supplies);
	if (ret < 0)
		return ret;

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_CLOCK_NON_CONTINUOUS;

	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	drm_panel_add(&ctx->panel);
	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		drm_panel_remove(&ctx->panel);
		return dev_err_probe(dev, ret, "Failed to attach to DSI host\n");
	}

	return 0;
}

static void hx8399c_holitech_remove(struct mipi_dsi_device *dsi)
{
	struct hx8399c_holitech *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id hx8399c_holitech_of_match[] = {
	{ .compatible = "meizu,m1721-hx8399c-holitech" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hx8399c_holitech_of_match);

static struct mipi_dsi_driver hx8399c_holitech_driver = {
	.probe = hx8399c_holitech_probe,
	.remove = hx8399c_holitech_remove,
	.driver = {
		.name = "panel-meizu-m1721-hx8399c-holitech",
		.of_match_table = hx8399c_holitech_of_match,
	},
};
module_mipi_dsi_driver(hx8399c_holitech_driver);

MODULE_AUTHOR("Generated with lmdpg from Meizu M6 Note vendor DT");
MODULE_DESCRIPTION("DRM driver for hx8399c holitech 1080p video mode dsi panel");
MODULE_LICENSE("GPL");
