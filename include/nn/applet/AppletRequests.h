/* nn::applet::CTR::detail's requests to the applet manager, as both games call them. */
#ifndef NN_APPLET_APPLET_REQUESTS_H
#define NN_APPLET_APPLET_REQUESTS_H

#include "common.h"

extern "C" {

/* Applet ids by position; each pointer may be NULL. */
s32 nn_applet_CTR_detail_GetAppletManInfo(s32 position, u32 *first, u32 *second, u32 *third, u32 *fourth);
u32 nn_applet_CTR_detail_PrepareToJumpToHomeMenu(void);

}

#endif
