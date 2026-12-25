/* sound/soundEffect.cpp: the delay and reverb effects on the two auxiliary buses, and their work buffers. */
#include "sound/SoundEffectDelay.h"
#include "shard/W9_W9Match8_WorkRecords.h"
#include "classes/Obj421a58.h"
#include "classes/Obj421a78.h"
#include "nn/os/WaitTimeSpans.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/Source/Sys/Gx/AsdGxCommandList.h"

extern "C" {
extern const SoundReverbFilterSize DAT_004d4668; /* the reverb's default filter lengths */
extern const char g_soundEffectSourceFileName[];

void nw_snd_FxDelay_SetParam(Obj421a58 *effect, const SoundEffectDelayParameters *parameters);
u32 nw_snd_FxDelay_GetRequiredMemSize(Obj421a58 *effect);
void nw_snd_FxDelay_AssignWorkBuffer(Obj421a58 *effect, void *buffer, u32 size);
s32 nw_snd_FxReverb_SetParam(Obj421a78 *effect, const SoundReverbParameters *parameters);
u32 nw_snd_FxReverb_GetRequiredMemSize(Obj421a78 *effect);
s32 nw_snd_FxReverb_AssignWorkBuffer(Obj421a78 *effect, void *buffer, u32 size);
void *asdMemoryAlloc(u32 heap, u32 alignment, u32 flags, u32 size, u32 option);
s32 soundSourceQueueReadyRequest(u32 bus, void *effect);
void soundEffectInitializeReverb();
}

/* The SDK's default settings of the two effects. */
struct SoundDelayDefaults : SoundEffectDelayParameters {
    SoundDelayDefaults()
    {
        time = 250; /* milliseconds */
        feedback = 0.4f;
        damping = 0.5f;
        surround = 0;
    }
};
struct SoundReverbDefaults : SoundReverbParameters {
    SoundReverbDefaults()
    {
        earlyReflectionTime = 60;
        fusedTime = 4000;
        preDelayTime = 100;
        coloration = 0.5f;
        damping = 0.4f;
        filterSize = &DAT_004d4668;
        earlyGain = 0.6f;
        fusedGain = 0.4f;
        useHighPassDamping = 0;
        surround = 0;
    }
};
struct SoundReverbDefaultFilterSize : SoundReverbFilterSize {
    SoundReverbDefaultFilterSize()
    {
        comb0 = 3040;
        comb1 = 3680;
        allPass = 2080;
    }
};

static void *g_soundEffectBuffers[2] = {NULL, NULL}; /* [0] delay, [1] reverb work buffer */
Obj421a58 g_soundDelayEffect;
SoundDelayDefaults g_soundDelayParameters;
Obj421a78 g_soundReverbEffect;
SoundReverbDefaults g_soundReverbParameters;
SoundReverbDefaultFilterSize g_soundReverbFilterSize;

extern "C" {

/* Sets up the delay effect on auxiliary bus 0 (A) unless resident entry 1 is present, then the
 * reverb. */
void soundEffectInitializeDelay()
{
    if (jyoucyuGetTableEntry(1) == 0) {
        g_soundDelayParameters.time = 150; /* milliseconds */
        g_soundDelayParameters.feedback = 0.1f;
        g_soundDelayParameters.damping = 0.7f;
        g_soundDelayParameters.surround = 1;
        nw_snd_FxDelay_SetParam(&g_soundDelayEffect, &g_soundDelayParameters);
        u32 bufferSize = nw_snd_FxDelay_GetRequiredMemSize(&g_soundDelayEffect);
        asdDebugTrace(g_soundEffectSourceFileName, 71);
        g_soundEffectBuffers[0] = asdMemoryAlloc(0x10000, 0x100, 0, bufferSize, 1);
        nw_snd_FxDelay_AssignWorkBuffer(&g_soundDelayEffect, g_soundEffectBuffers[0], bufferSize);
        soundSourceQueueReadyRequest(0, &g_soundDelayEffect);
    }
    soundEffectInitializeReverb();
}

/* Sets up the reverb effect on auxiliary bus 1 (B) unless resident entry 1 is present. */
void soundEffectInitializeReverb()
{
    if (jyoucyuGetTableEntry(1) != 0)
        return;
    g_soundReverbParameters.earlyReflectionTime = 90;
    g_soundReverbParameters.fusedTime = 1200;
    g_soundReverbParameters.preDelayTime = 30;
    g_soundReverbParameters.coloration = 0.5f;
    g_soundReverbParameters.damping = 0.8f;
    g_soundReverbFilterSize.comb0 = 3040;
    g_soundReverbFilterSize.comb1 = 3680;
    g_soundReverbFilterSize.allPass = 2080;
    g_soundReverbParameters.filterSize = &g_soundReverbFilterSize;
    g_soundReverbParameters.earlyGain = 0.4f;
    g_soundReverbParameters.fusedGain = 0.4f;
    g_soundReverbParameters.surround = 1;
    g_soundReverbParameters.useHighPassDamping = 0;
    nw_snd_FxReverb_SetParam(&g_soundReverbEffect, &g_soundReverbParameters);
    u32 bufferSize = nw_snd_FxReverb_GetRequiredMemSize(&g_soundReverbEffect);
    asdDebugTrace(g_soundEffectSourceFileName, 108);
    void *buffer = g_soundEffectBuffers[1] = asdMemoryAlloc(0x10000, 0x100, 0, bufferSize, 1);
    nw_snd_FxReverb_AssignWorkBuffer(&g_soundReverbEffect, buffer, bufferSize);
    soundSourceQueueReadyRequest(1, &g_soundReverbEffect);
}

/* Frees the two sound effect buffers, if allocated. */
void soundEffectFreeBuffers(void)
{
    if (g_soundEffectBuffers[0] != NULL) {
        asdMemFree(g_soundEffectBuffers[0]);
        g_soundEffectBuffers[0] = NULL;
    }
    if (g_soundEffectBuffers[1] != NULL) {
        asdMemFree(g_soundEffectBuffers[1]);
        g_soundEffectBuffers[1] = NULL;
    }
}

} /* extern "C" */
