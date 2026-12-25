#include "shard/Shard0041.h"
#include "code/Code0041_Smt4a.h"
#include "script/scrScriptProcess.h"

extern "C" {

typedef struct SceneObj {
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ u32 buf18;
    /* 0x1C */ ScriptProcess *proc1C;
    /* 0x20 */ u32 buf20;
    /* 0x24 */ u32 buf24;
    /* 0x28 */ ScriptProcess *proc28;
    /* 0x2C */ u32 buf2C;
    /* 0x30 */ u8 unk30[0x12];
    /* 0x42 */ u16 unk42;
} SceneObj;

extern void FUN_00371f18(void);
extern void FUN_003a7b2c(void);
extern void gameGlobalsSetSceneState(s32 value);
extern void statusDownSwitchTab(u32 value);
extern void FUN_0023b45c(s32 flag);
extern void gameGlobalsSetOverlayActive(u8 value);
extern void FUN_0033449c(s32 value);
extern void gameGlobalsReleaseReference(void);
extern void buttonHelpSetPanelState(u8 value);
extern void buttonHelpSetPreset(u32 preset);
extern void campButtonHelpRelease(void);
extern void asdMemFree(u32 ptr);
extern u32 dataTableFree(u32 id);

/* Tears down the scene: resets global state, plays the closing sound and frees the owned buffers and script processes. */
void sceneObjDestroy(SceneObj *scene)
{
    FUN_00371f18();
    FUN_003a7b2c();
    gameGlobalsSetSceneState(0);
    statusDownSwitchTab(0);
    FUN_0023b45c(0);
    gameGlobalsSetOverlayActive(0);
    FUN_0033449c(0);
    gameGlobalsReleaseReference();
    buttonHelpSetPanelState(0);
    buttonHelpSetPreset(scene->unk42);
    campButtonHelpRelease();
    if (scene->proc1C != 0) {
        scrScriptProcessDestroy(scene->proc1C);
        scene->proc1C = 0;
    }
    if (scene->buf18 != 0) {
        asdMemFree(scene->buf18);
        scene->buf18 = 0;
    }
    if (scene->buf20 != 0) {
        asdMemFree(scene->buf20);
        scene->buf20 = 0;
    }
    if (scene->proc28 != 0) {
        scrScriptProcessDestroy(scene->proc28);
        scene->proc28 = 0;
    }
    if (scene->buf24 != 0) {
        asdMemFree(scene->buf24);
        scene->buf24 = 0;
    }
    if (scene->buf2C != 0) {
        asdMemFree(scene->buf2C);
        scene->buf2C = 0;
    }
    dataTableFree(0x25);
}

} /* extern "C" */
