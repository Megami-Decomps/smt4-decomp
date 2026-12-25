/* The entries Apocalypse's draw sort (FUN_0016b8a8) orders, and its two comparators. */
#ifndef GFX_DRAWSORTENTRY_H
#define GFX_DRAWSORTENTRY_H

#include "common.h"

struct DrawSortPiece {
    /* 0x00 */ u8 unk00[6];
    /* 0x06 */ u16 flags;       /* the low byte is the draw priority */
};

struct DrawSortMaterial {
    /* 0x00 */ u8 unk00[0x28];
    /* 0x28 */ const char *name;
};

// A sortable 0x30-byte entry.
struct SortEntry {
    /* 0x00 */ DrawSortPiece *piece;
    /* 0x04 */ DrawSortMaterial *material;
    /* 0x08 */ f32 keys[6];
    /* 0x20 */ s32 fields[3];
    /* 0x2C */ f32 depth;
};

struct AscendingCompare;
struct DescendingCompare;

extern "C" {
/* Whether `left` sorts before `right`: by priority, then material name, then depth (larger first
 * for the ascending comparator, smaller first for the descending one). */
bool drawSortLessAscending(const AscendingCompare *compare, const SortEntry *left, const SortEntry *right);
bool drawSortLessDescending(const DescendingCompare *compare, const SortEntry *left, const SortEntry *right);
}

#endif
