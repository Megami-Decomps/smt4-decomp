#ifndef ASDSDK_SOURCE_GFX_ASDTEXMANAGER_ASDTMTEXRESOURCE_H
#define ASDSDK_SOURCE_GFX_ASDTEXMANAGER_ASDTMTEXRESOURCE_H

#include "common.h"

/* Releases the loaded resources for a node of the texture table; returns 0. */
extern "C" s32 asdTMTexTableReleaseNode(s32 table, s32 node);

#endif
