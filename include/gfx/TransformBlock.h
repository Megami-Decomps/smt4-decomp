/* The node transform the XYZ Euler builder (smt4 FUN_00236350, smt4a transformSetEulerXyz) writes. */
#ifndef GFX_TRANSFORMBLOCK_H
#define GFX_TRANSFORMBLOCK_H

#include "common.h"

/* Three rows of rotation plus translation, and the dirty flags in the last word. */
struct TransformBlock {
    /* 0x00 */ f32 rotation00, rotation01, rotation02;
    /* 0x0C */ u32 translationX;
    /* 0x10 */ f32 rotation10, rotation11, rotation12;
    /* 0x1C */ u32 translationY;
    /* 0x20 */ f32 rotation20, rotation21, rotation22;
    /* 0x2C */ u32 translationZ;
    /* 0x30 */ u32 unk30[3];
    /* 0x3C */ u32 flags;
};
struct TranslationBits { u32 x, y, z; };

#endif
