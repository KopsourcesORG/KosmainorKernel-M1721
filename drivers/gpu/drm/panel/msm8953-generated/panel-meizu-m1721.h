/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __PANEL_MEIZU_M1721_H__
#define __PANEL_MEIZU_M1721_H__

#include <drm/drm_modes.h>
#include <drm/drm_panel.h>

struct gpio_desc;
struct mipi_dsi_device;
struct mipi_dsi_multi_context;
struct regulator_bulk_data;

struct m1721_panel {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
	struct regulator_bulk_data *supplies;
	const struct m1721_panel_variant *variant;
};

struct m1721_panel_variant {
	const char *name;
	struct drm_display_mode mode;
	void (*reset)(struct m1721_panel *ctx);
	int (*on)(struct m1721_panel *ctx);
	int (*off)(struct m1721_panel *ctx);
};

extern const struct m1721_panel_variant hx8399c_tcl_variant;
extern const struct m1721_panel_variant hx8399c_holitech_variant;
extern const struct m1721_panel_variant ili7807d_txdkj_variant;

void m1721_dcs_long_write_multi(struct mipi_dsi_multi_context *ctx,
				const u8 *data, size_t len);

#define m1721_dcs_long_write_seq_multi(ctx, seq...) do { \
	const u8 d[] = { seq }; \
	m1721_dcs_long_write_multi(ctx, d, ARRAY_SIZE(d)); \
} while (0)

#endif
