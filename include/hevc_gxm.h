// SPDX-License-Identifier: AGPL-3.0-only
#ifndef PV_HEVC_GXM_H
#define PV_HEVC_GXM_H
#include "hevc_sw.h"
typedef struct PvHevcGxm PvHevcGxm;
PvHevcGxm *pv_hevc_gxm_open(void);
/* Experimental: 2 or 3 textures, omit clear only for full-screen opaque copy. */
PvHevcGxm *pv_hevc_gxm_open_ex(unsigned textures,bool no_clear);
int pv_hevc_gxm_present(PvHevcGxm *,const PvHevcPicture *);
int pv_hevc_gxm_close(PvHevcGxm *);
#endif
