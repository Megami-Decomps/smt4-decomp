/* NON_MATCHING: 2 lines, one symbol name: the delay effect's destructor is still called FUN_00378e28 in the image's
 * symbols (it is Obj421a58::~Obj421a58, which armcc registers here). */
#include "classes/Obj421a58.h"
#include "classes/Obj421a78.h"

/* The effects' work buffers and the word that follows them. */
struct SoundEffectBuffers {
    explicit SoundEffectBuffers(s64 initialId) : id(initialId) {}
    /* 0x00 */ void *work[2]; /* [0] delay, [1] reverb */
    /* 0x08 */ s64 id;
};

/* Two cleared words. */
struct SoundEffectPair {
    SoundEffectPair(u32 first, u32 second) : first(first), second(second) {}
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
};

/* The delay effect's settings. */
struct SoundDelayParameters {
    SoundDelayParameters() : interval(250), rise(0.4f), fall(0.5f), enabled(0) {}
    /* 0x00 */ u32 interval;
    /* 0x04 */ f32 rise;
    /* 0x08 */ f32 fall;
    /* 0x0C */ u8 enabled;
};

/* Three settings given together. */
struct SoundReverbTriple {
    SoundReverbTriple(u32 a, u32 b, u32 c) : a(a), b(b), c(c) {}
    /* 0x00 */ u32 a;
    /* 0x04 */ u32 b;
    /* 0x08 */ u32 c;
};

extern "C" {
extern const u32 DAT_004d4668[];
}

/* The reverb effect's settings. */
struct SoundReverbDefaults {
    SoundReverbDefaults()
        : times(60, 4000, 100), fall(0.5f), rise(0.4f), source(DAT_004d4668), ratio(0.6f), gain(0.4f), enabled(0),
          unk21(0), sizes(0xbe0, 0xe60, 0x820)
    {
    }
    /* 0x00 */ SoundReverbTriple times;
    /* 0x0C */ f32 fall;
    /* 0x10 */ f32 rise;
    /* 0x14 */ const u32 *source;
    /* 0x18 */ f32 ratio;
    /* 0x1C */ f32 gain;
    /* 0x20 */ u8 enabled;
    /* 0x21 */ u8 unk21;
    /* 0x24 */ SoundReverbTriple sizes;
};
typedef char SoundReverbParametersSizeCheck[sizeof(SoundReverbDefaults) == 0x30 ? 1 : -1];

extern "C" {

/* The two global sound effects, each followed by its default settings. */
SoundEffectBuffers g_soundEffectBuffers(-1);
SoundEffectPair DAT_0044e0f0(0, 0);
Obj421a58 g_soundDelayEffect;
SoundDelayParameters g_soundDelayParameters;
Obj421a78 g_soundReverbEffect;
SoundReverbDefaults g_soundReverbParameters;

} /* extern "C" */
