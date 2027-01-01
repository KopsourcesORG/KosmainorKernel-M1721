// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2027 postmarketOS m1721 port

#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <linux/regulator/consumer.h>
#include <linux/string.h>

#include <video/mipi_display.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_probe_helper.h>

#include "panel-meizu-m1721.h"

static char *variant_override;
module_param_named(variant, variant_override, charp, 0444);
MODULE_PARM_DESC(variant, "Override lk2nd panel selection (tcl, holitech, txdkj)");

static const struct of_device_id m1721_panel_of_match[] = {
	{ .compatible = "meizu,m1721-hx8399c-tcl", .data = &hx8399c_tcl_variant },
	{ .compatible = "meizu,m1721-hx8399c-holitech", .data = &hx8399c_holitech_variant },
	{ .compatible = "meizu,m1721-ili7807d-txdkj", .data = &ili7807d_txdkj_variant },
	{ .compatible = "meizu,m1721-panel", .data = &hx8399c_tcl_variant },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, m1721_panel_of_match);

static const struct m1721_panel_variant *m1721_get_variant(struct device *dev)
{
	const struct of_device_id *match;

	if (!variant_override)
		return of_device_get_match_data(dev);

	for (match = m1721_panel_of_match; match->compatible[0]; match++) {
		const struct m1721_panel_variant *variant = match->data;

		if (!strcmp(variant_override, variant->name))
			return variant;
	}

	return NULL;
}

static const struct regulator_bulk_data m1721_supplies[] = {
	{ .supply = "vsp" },
	{ .supply = "vsn" },
};

/* The vendor sequences include DCS long packets with two-byte payloads. */
void m1721_dcs_long_write_multi(struct mipi_dsi_multi_context *ctx,
				const u8 *data, size_t len)
{
	struct mipi_dsi_device *dsi = ctx->dsi;
	const struct mipi_dsi_host_ops *ops = dsi->host->ops;
	struct mipi_dsi_msg msg = {
		.channel = dsi->channel,
		.type = MIPI_DSI_DCS_LONG_WRITE,
		.flags = MIPI_DSI_MSG_USE_LPM,
		.tx_buf = data,
		.tx_len = len,
	};
	ssize_t ret;

	if (ctx->accum_err)
		return;

	ret = (ops && ops->transfer) ? ops->transfer(dsi->host, &msg) : -ENOSYS;
	if (ret < 0) {
		ctx->accum_err = ret;
		dev_err(&dsi->dev, "Failed to write DCS long command %#x: %zd\n",
			data[0], ret);
	}
}

static int m1721_prepare(struct drm_panel *panel)
{
	struct m1721_panel *ctx = container_of(panel, struct m1721_panel, panel);
	int ret;

	ret = regulator_bulk_enable(ARRAY_SIZE(m1721_supplies), ctx->supplies);
	if (ret < 0)
		return ret;

	ctx->variant->reset(ctx);
	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;
	ret = ctx->variant->on(ctx);
	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	if (ret < 0) {
		dev_err(panel->dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		regulator_bulk_disable(ARRAY_SIZE(m1721_supplies), ctx->supplies);
	}

	return ret;
}

static int m1721_unprepare(struct drm_panel *panel)
{
	struct m1721_panel *ctx = container_of(panel, struct m1721_panel, panel);
	int ret;

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;
	ret = ctx->variant->off(ctx);
	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	if (ret < 0)
		dev_err(panel->dev, "Failed to uninitialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	return regulator_bulk_disable(ARRAY_SIZE(m1721_supplies), ctx->supplies);
}

static int m1721_get_modes(struct drm_panel *panel, struct drm_connector *connector)
{
	struct m1721_panel *ctx = container_of(panel, struct m1721_panel, panel);

	return drm_connector_helper_get_modes_fixed(connector, &ctx->variant->mode);
}

static const struct drm_panel_funcs m1721_panel_funcs = {
	.prepare = m1721_prepare,
	.unprepare = m1721_unprepare,
	.get_modes = m1721_get_modes,
};

static void m1721_panel_remove(void *data)
{
	drm_panel_remove(data);
}

static int m1721_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	const struct m1721_panel_variant *variant;
	struct m1721_panel *ctx;
	int ret;

	variant = m1721_get_variant(dev);
	if (!variant)
		return dev_err_probe(dev, -EINVAL, "Invalid panel variant: %s\n",
				     variant_override ?: "no match");

	ctx = devm_drm_panel_alloc(dev, struct m1721_panel, panel,
				   &m1721_panel_funcs, DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ret = devm_regulator_bulk_get_const(dev, ARRAY_SIZE(m1721_supplies),
					   m1721_supplies, &ctx->supplies);
	if (ret < 0)
		return dev_err_probe(dev, ret, "Failed to get regulators\n");

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset GPIO\n");

	ctx->dsi = dsi;
	ctx->variant = variant;
	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_CLOCK_NON_CONTINUOUS;
	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	drm_panel_add(&ctx->panel);
	ret = devm_add_action_or_reset(dev, m1721_panel_remove, &ctx->panel);
	if (ret)
		return ret;

	ret = devm_mipi_dsi_attach(dev, dsi);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to attach to DSI host\n");

	dev_info(dev, "Using %s panel%s\n", variant->name,
		 variant_override ? " (override)" : "");
	return 0;
}

static struct mipi_dsi_driver m1721_panel_driver = {
	.probe = m1721_probe,
	.driver = {
		.name = "panel-meizu-m1721-hx8399c-tcl",
		.of_match_table = m1721_panel_of_match,
	},
};
module_mipi_dsi_driver(m1721_panel_driver);

MODULE_DESCRIPTION("DRM driver for Meizu M6 Note video mode DSI panels");
MODULE_LICENSE("GPL");
