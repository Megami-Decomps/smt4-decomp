/* The map's model groups: up to 64 entries and the twelve model slots they are shown in. The file's name is not
 * known; FUN_001e2d88 and FUN_002f400c work on the same groups and are not rewritten yet. */
#include "gfx/ModelGroups.h"
#include "game/GameState.h"
#include "nn/os/WaitTimeSpans.h"
#include "AsdSDK/Source/Gfx/Model/AsdMotionControlApi.h"
#include <string.h>

/* The head of the groups' storage, as the request that drives them. */
struct ModelGroupsRequest {
    /* 0x00 */ s32 state;
    /* 0x04 */ u32 progress;
    /* 0x08 */ u32 elapsed;
    /* 0x0c */ u16 kind;
    /* 0x0e */ u16 value;
};
/* Named floats in the shared slot's padding would raise the union's alignment. */
struct ModelGroupResumeSlot {
    u8 active, dirty, visible, unk03;
    f32 position[3];
    f32 yaw;
    s32 animation;
    u8 unk18[8];
    AsdMdlObject *model;
    u8 pending;
    u8 unk25[7];
};
struct ModelGroupsModeView { u8 unk00[0xC]; u16 mode; };
typedef char ModelGroupResumeOffsets[(sizeof(ModelGroupResumeSlot) == 0x2C && offsetof(ModelGroupResumeSlot, animation) == 0x14) ? 1 : -1];

extern "C" {
void modelPartSetRotationDegrees(AsdMdlNode *, s32, f32, f32, f32);
void FUN_001e2d88();
}

ModelGroups g_modelGroupsStorage;
ModelGroups *g_modelGroups = &g_modelGroupsStorage;

static inline void suspendModelGroupSlot(ModelGroupResumeSlot *slot)
{
    AsdMdlObject *model = slot->model;
    if (!(model->flags & 2)) {
        model->flags |= 2;
        model->node->sceneNode->positionFollowed = 0;
        modelSetScale(slot->model->node, 0.0f);
    }
}
static inline void showModelGroupSlot(ModelGroupResumeSlot *slot)
{
    AsdMdlObject *model = slot->model;
    if (model->flags & 2) {
        model->flags &= ~2;
        model->node->sceneNode->positionFollowed = 1;
        modelSetScale(slot->model->node, 1.0f);
    }
}
extern "C" {

/* NON_MATCHING: the group-pointer address, main-bank pointer and subordinate loop counters use r3/ip opposite retail. */
/* Clears the model group entries and their associated model slots. */
void uiSubMenuResetWork()
{
    g_gameState.map.unk14 = 0;
    ModelGroups *groups = g_modelGroups;
    groups->entries.unk00 = 0;
    groups->entries.mode = 0;
    groups->entries.unk0e = 0;
    groups->entries.active = 1;
    for (s32 index = 0; index < 64; ++index) {
        ModelGroupEntry *entry = &groups->entries.records[index];
        entry->active = 0;
        entry->changed = 0;
        entry->state = 0;
        entry->elapsed = 0;
        entry->delay = 0;
        entry->visible = 0;
        entry->position[0] = 0.0f;
        entry->position[1] = 0.0f;
        entry->position[2] = 0.0f;
        entry->unk20 = 0.0f;
        entry->transition = 0;
        entry->bank = 0;
        entry->unk34 = 0;
        entry->unk38 = 0;
        entry->unk3c = 0;
        memset(entry->triggerIds, 0, sizeof(entry->triggerIds));
        entry->slotIndex = MODEL_GROUP_UNASSIGNED;
    }
    for (s32 index = 0; index < 9; ++index)
        modelGroupResetSlot(&g_modelGroups->primary[index]);
    for (s32 index = 0; index < 3; ++index)
        modelGroupResetSlot(&g_modelGroups->secondary[index]);
}

/* NON_MATCHING: 110 lines (the source of Apocalypse's twin FUN_002d8cec): retail threads the group test into the
 * inner loop's entries (jumping straight to the primary or secondary slot address) and reloads the model before the
 * motion call; saved registers differ from there. */
/* Hides the active map objects while the game is loading, then restores their visibility and saved transforms. */
void mapObjectVisibilityRestore(void)
{
    if (reinterpret_cast<const ModelGroupsModeView *>(g_modelGroups)->mode != 22)
        return;
    FUN_001e2d88();
    for (s32 group = 0; group < 2; ++group) {
        s32 count = group == 0 ? 9 : 3;
        for (s32 i = 0; i < count; ++i) {
            ModelGroupSlot *storage = group == 0 ? &g_modelGroups->primary[i] : &g_modelGroups->secondary[i];
            ModelGroupResumeSlot *slot = reinterpret_cast<ModelGroupResumeSlot *>(storage);
            if (slot->active) {
                if (g_gameState.loading) {
                    suspendModelGroupSlot(slot);
                    slot->dirty = 1;
                } else if (slot->dirty) {
                    if (slot->visible)
                        showModelGroupSlot(slot);
                    else
                        suspendModelGroupSlot(slot);
                    nodeSetTranslation(slot->model->node, 0, slot->position);
                    modelPartSetRotationDegrees(slot->model->node, 0, 0.0f, slot->yaw, 0.0f);
                    if (asdMdlNodeGetCurrentMotion(slot->model->node) != slot->animation)
                        modelSelectPrimaryMotion(slot->model->node, slot->animation, 0.0f);
                    slot->dirty = 0;
                }
            }
        }
    }
}

/* Tears down both model groups in reverse order, then clears all entry activation bits. */
void gfxDestroyModelGroups(void)
{
    for (s32 i = 8; i >= 0; --i) {
        ModelGroupSlot *slot = &g_modelGroups->primary[i];
        if (slot->active != 0) {
            slot->active = 0;
            if (slot->model != NULL) {
                asdMdlManagerDestroy(slot->model);
                slot->model = NULL;
            }
        }
    }
    for (s32 i = 2; i >= 0; --i) {
        ModelGroupSlot *slot = &g_modelGroups->secondary[i];
        if (slot->active != 0) {
            slot->active = 0;
            if (slot->model != NULL) {
                asdMdlManagerDestroy(slot->model);
                slot->model = NULL;
            }
        }
    }
    ModelGroups *groups = g_modelGroups;
    for (s32 i = 0; i < 64; ++i) {
        groups->entries.records[i].active = 0;
    }
}

/* Marks active models in both groups for destruction and clears their pending flags. */
void modelGroupsMarkActiveDestroy(void)
{
    for (s32 i = 8; i >= 0; --i) {
        ModelGroups *groups = g_modelGroups;
        ModelGroupSlot *slot = &groups->primary[i];
        AsdMdlObject *model = NULL;
        if (slot->active) {
            model = slot->model;
        }
        if (slot->active && model != NULL) {
            asdMdlManagerMarkDestroy(model);
            slot->pending = 0;
        }
    }
    for (s32 i = 2; i >= 0; --i) {
        ModelGroups *groups = g_modelGroups;
        ModelGroupSlot *slot = &groups->secondary[i];
        AsdMdlObject *model = NULL;
        if (slot->active) {
            model = slot->model;
        }
        if (slot->active && model != NULL) {
            asdMdlManagerMarkDestroy(model);
            slot->pending = 0;
        }
    }
}

/* Initializes the request, selecting the special state for kind 22. */
void FUN_002d3e88(u32 kind, u16 value)
{
    ModelGroupsRequest *request = reinterpret_cast<ModelGroupsRequest *>(g_modelGroups);
    request->kind = kind;
    request->value = value;
    request->progress = 0;
    request->elapsed = 0;
    request->state = 10;
    if (kind != 22) {
        request->state = 99;
    }
}

} /* extern "C" */
