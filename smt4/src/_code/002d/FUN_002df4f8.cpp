#include "common.h"

struct CameraRestoreVector {
    f32 x;
    f32 y;
    f32 z;
};
struct CameraRestoreSnapshot {
    /* 0x00 */ CameraRestoreVector vectors[2];
    /* 0x18 */ u8 unk18[0x2c];
};
struct CameraRestoreState {
    /* 0x000 */ u8 unk000[0x34];
    /* 0x034 */ CameraRestoreVector currentVectors[2];
    /* 0x04c */ CameraRestoreVector savedVectors[2];
    /* 0x064 */ u8 unk064[0x24c];
    /* 0x2b0 */ u8 active;
    /* 0x2b1 */ u8 unk2b1[3];
    /* 0x2b4 */ void *object;
};
struct CameraRestoreGlobals {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ CameraRestoreState *state;
};

extern "C" {
extern CameraRestoreGlobals g_lmapViewHolder;
void cameraExportParameters(CameraRestoreSnapshot *snapshot, void *object);
void modelRemoveFromSlotList(void *object, u32 value);
void gfxObjectDestroy(void *object);
void FUN_00276a3c();

/* Restores the map camera from its clip's exported parameters, then removes and destroys the clip object. */
void FUN_002df4f8()
{
    CameraRestoreSnapshot snapshot;
    cameraExportParameters(&snapshot, g_lmapViewHolder.state->object);
    CameraRestoreState *state = g_lmapViewHolder.state;
    /* The exported eye ([0]) and target ([1]) become both the current and the applied look-at, target first. */
    const CameraRestoreVector target = snapshot.vectors[1];
    state->currentVectors[1] = target;
    const CameraRestoreVector eye = snapshot.vectors[0];
    state->currentVectors[0] = eye;
    state->savedVectors[1] = target;
    state->savedVectors[0] = eye;
    modelRemoveFromSlotList(state->object, 0);
    gfxObjectDestroy(g_lmapViewHolder.state->object);
    state = g_lmapViewHolder.state;
    state->object = NULL;
    state->active = 0;
    FUN_00276a3c();
}
}
