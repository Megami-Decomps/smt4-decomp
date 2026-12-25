/* NON_MATCHING: 16 lines: the streams tree is cleared with erase(begin(), end()) and the kind is read before the
 * stream state is reset, as in smt4a's MoLivePlayer::reset and moLivePlayerSetWorker; retail clears header.first
 * with two word stores of one zero register where the build uses strd. */
#include "common.h"
#include "mobiclip/MoLivePlayer.h"
#include "mobiclip/MoLiveObjectHandleMap.h"

struct SourceBindingOwner {
    /* 0x0000 */ PlayerQuad header;
    /* 0x0010 */ u8 unk0010[0x1404];
    /* 0x1414 */ MoLive::ObjectHandleMap map;
    /* 0x1434 */ PlayerArray list;
    /* 0x1444 */ u8 unk1444[0x2c];
    /* 0x1470 */ PlayerWorker *source;
    /* 0x1474 */ u32 unk1474;
    /* 0x1478 */ u32 error;
    /* 0x147C */ u32 capacity;
    /* 0x1480 */ u32 unk1480;
    /* 0x1484 */ u8 unk1484;
    /* 0x1485 */ u8 started;
    /* 0x1486 */ u8 modified;
    /* 0x1487 */ u8 flag1487;
    /* 0x1488 */ u8 type;
    /* 0x1489 */ u8 flag1489;

    void resetStreamState()
    {
        header.first = 0;
        header.second = 0;
        error = 64;
        capacity = 0x10000;
        flag1487 = 0;
        flag1489 = 0;
    }
};

extern "C" void FUN_0022c564(PlayerArray *array, u32 *first, u32 *last);

/* Clear the old source's lookup state, then bind and validate the replacement. */
extern "C" u32 moLivePlayerSetWorker(SourceBindingOwner *owner, PlayerWorker *source)
{
    if (source == NULL) {
        return 64;
    }
    if (owner->source != NULL) {
        owner->map.erase(owner->map.begin(), owner->map.end());
        PlayerArray *list = &owner->list;
        FUN_0022c564(list, 0, list->capacity);
        list->capacity = 0;
        owner->header.first = 0;
        owner->error = 64;
        owner->started = 1;
        owner->modified = 0;
    }
    owner->source = source;
    if (!owner->source->isReady()) {
        return 65;
    }
    owner->type = owner->source->getKind();
    owner->resetStreamState();
    return 0;
}
