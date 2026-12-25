/* The number fonts of IV's UI texture sheet (file 2, table 13): fixed-width digit glyphs in seven
 * styles, drawn one texture per character. Apocalypse's has twelve (smt4a/include/ui/NumberFont.h). */
#ifndef UI_NUMBERFONT_H
#define UI_NUMBERFONT_H

#include "common.h"

/* The advance of one glyph of the number font `kind`. */
static __inline s32 numberGlyphWidth(u32 kind)
{
    switch (kind) {
    case 0:
        return 7;
    case 1:
    case 2:
    case 3:
        return 4;
    case 4:
    case 5:
        return 13;
    case 6:
        return 8;
    default:
        return 0;
    }
}

#endif
