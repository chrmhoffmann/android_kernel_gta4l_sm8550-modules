/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _VIDC_MSM_BUS_COMPAT_H_
#define _VIDC_MSM_BUS_COMPAT_H_

#include <linux/device.h>
#include <linux/interconnect.h>
#include <linux/limits.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/types.h>

struct msm_bus_client_handle {
	struct icc_path *path;
	char name[32];
};

/* @dev: device of the bus node, its interconnects property has the path */
static inline struct msm_bus_client_handle *
vidc_icc_bus_register(struct device *dev, const char *name)
{
	struct msm_bus_client_handle *cl;

	cl = kzalloc(sizeof(*cl), GFP_KERNEL);
	if (!cl)
		return ERR_PTR(-ENOMEM);

	strscpy(cl->name, name ? name : "vidc-bus", sizeof(cl->name));

	cl->path = of_icc_get(dev, NULL);
	if (IS_ERR_OR_NULL(cl->path)) {
		int rc = cl->path ? PTR_ERR(cl->path) : -ENODEV;

		pr_err("msm_vidc: no path for bus %s: %d\n", cl->name, rc);
		kfree(cl);
		return ERR_PTR(rc);
	}
	return cl;
}

static inline void msm_bus_scale_unregister(struct msm_bus_client_handle *cl)
{
	if (!cl)
		return;
	if (cl->path) {
		icc_set_bw(cl->path, 0, 0);
		icc_put(cl->path);
		cl->path = NULL;
	}
	kfree(cl);
}

static inline int msm_bus_scale_update_bw(struct msm_bus_client_handle *cl,
					  u64 ab, u64 ib)
{
	u64 ab_kbps, ib_kbps;
	u32 avg, peak;
	int rc;

	if (!cl || !cl->path)
		return 0;

	/* hfi_common passes Bps (ab_kbps * 1000); 5.15 icc_set_bw expects kBps */
	ab_kbps = ab ? ((ab / 1000) ? (ab / 1000) : 1) : 0;
	ib_kbps = ib ? ((ib / 1000) ? (ib / 1000) : 1) : 0;
	avg = (ab_kbps > U32_MAX) ? U32_MAX : (u32)ab_kbps;
	peak = ib_kbps ? ((ib_kbps > U32_MAX) ? U32_MAX : (u32)ib_kbps) : avg;
	rc = icc_set_bw(cl->path, avg, peak);
	pr_info("msm_vidc: icc_set_bw(%s, avg=%u peak=%u kBps) rc=%d\n",
		cl->name, avg, peak, rc);
	return rc;
}

#endif
