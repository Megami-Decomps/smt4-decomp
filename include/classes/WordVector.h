#ifndef CLASSES_WORD_VECTOR_H
#define CLASSES_WORD_VECTOR_H

#include "common.h"

extern "C" void asdOperatorDeleteArray(void *allocation);

struct WordVector {
    WordVector() : begin(NULL), end(NULL), capacityEnd(NULL) {}
    WordVector(u32 count);
    WordVector &operator=(const WordVector &other);
    ~WordVector() { asdOperatorDeleteArray(begin); }
    /* 0x00 */ u32 *begin;
    /* 0x04 */ u32 *end;
    /* 0x08 */ u32 *capacityEnd;
};

/* Non-owning word ranges (gfx/InheritedValues.h). */
struct WordRange {
    /* 0x00 */ u32 *begin;
    /* 0x04 */ u32 *end;
};

/* A non-owning range of pointers. */
struct PointerRange {
    /* 0x00 */ void **begin;
    /* 0x04 */ void **end;
};

/* The cursor owner's lists of cached pointers. */
struct CursorFlagLists {
    /* 0x00 */ u8 unk00[0x6C];
    /* 0x6C */ PointerRange first;
    /* 0x74 */ u8 unk74[0xC];
    /* 0x80 */ PointerRange second;
    /* 0x88 */ u8 unk88[8];
    /* 0x90 */ PointerRange third;
};

#endif
