#include "common.h"

extern "C" {

void *FUN_001afa44(void); /* the thread manager's instance */
void nn_snd_CTR_ThreadManager_StartSoundThread(void *manager, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

/* Starts the sound thread: forwards every argument to the thread manager. */
void nn_snd_CTR_StartSoundThread(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    nn_snd_CTR_ThreadManager_StartSoundThread(FUN_001afa44(), a, b, c, d, e, f, g);
}

} /* extern "C" */
