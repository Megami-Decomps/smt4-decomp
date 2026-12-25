/* NON_MATCHING: 27 lines: retail keeps the archive in r6 and the index in r7 (swapped here), tests the ADPCM pointer
 * with cmp before moving it to r2, and clamps the sample rate with a zero register (mov r1,#0; movlt r0,r1). */
#include "sound/SoundChannelVoice.h"
#include "code/Code0012_Smt4.h"

extern "C" {
extern u8 g_dspsndState;
const u8 *FUN_0013ac6c(u32 archive, s32 index);
u8 nn_snd_CTR_Dspsnd_SetChannelAdpcmParam(void *state, u8 channel, const void *parameters); // declcheck: local (only the generated prototype list declares it, with untyped words)

/* Prepares the channel's format, sample rate and optional ADPCM decoder parameters. */
bool FUN_001294e0(SoundChannelVoice *voice, u32 archive, WaveBuffer *initial, WaveBuffer *loop, s32 index)
{
    const WaveArchiveEntry *info = (const WaveArchiveEntry *)soundBlockGetPayloadEnd((Block *)archive);
    if (info->format == 2) {
        const u8 *adpcm = FUN_0013ac6c(archive, index);
        if (adpcm != NULL) {
            nn_snd_CTR_Dspsnd_SetChannelAdpcmParam(&g_dspsndState, (u8)voice->channel, adpcm);
        }
    }
    voice->status = 1;
    voice->format = info->format;
    s32 sampleRate = 0;
    if (info->sampleRate > 0) {
        sampleRate = info->sampleRate;
    }
    voice->sampleRate = sampleRate;
    voice->dirtyFlags |= 2;
    return true;
}

} /* extern "C" */
