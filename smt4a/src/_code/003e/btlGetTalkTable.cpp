#include "battle/BtlTables.h"

extern "C" {

void *dataTableFileGetTable(void *file, u32 index);

/* The part of the battle state that holds the loaded file. */
struct BtlTalkBaseDataView {
    /* 0x0000 */ u8 unk0000[0x2270];
    /* 0x2270 */ void *talkBaseData;
};

void *btlGetTalkTable(BtlMainStateA *state, u32 section)
{
    void *file = reinterpret_cast<BtlTalkBaseDataView *>(state)->talkBaseData;

    if (file != NULL) {
        return dataTableFileGetTable(file, section);
    }
    return file;
}

} /* extern "C" */
