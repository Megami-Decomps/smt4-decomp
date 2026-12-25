#include "common.h"
#include "runtime/Stdio.h"

extern "C" {

extern const char DAT_0052a9a8[]; /* "I009017" */
extern const char DAT_0052a9b0[]; /* "I009018" */

u32 messageVoiceBankGet(void);
void voiceRequestPlayFileByName(const char *name, u32 handle, s32 a, s32 b, f32 x, f32 y);

static void itemEffectFormatName(char *name, s32 item)
{
    switch (item) {
    case 0x124:
        __2sprintf(name, DAT_0052a9a8);
        break;
    case 0x125:
        __2sprintf(name, DAT_0052a9b0);
        break;
    }
}

/* Play the image effect for item 0x124 or 0x125. */
void itemEffectPlay(s32 item)
{
    char name[64] = {0};

    itemEffectFormatName(name, item);
    voiceRequestPlayFileByName(name, messageVoiceBankGet(), 2, 0, 0.707f, 0.707f);
}

} /* extern "C" */
