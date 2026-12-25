#include "battle/BtlTalkModule.h"

extern "C" {

u32 btlGetActiveShareRating(void);
u32 messageAuxDispatch(u32 messages, u32 name);

/* Script command: shows a message of the talk's file, spoken by the enemy talked to; 0 while it is on screen. */
u32 scrComm_Talk_ShowMessage(void)
{
    u32 messages = (u32)g_btlTalk->messageFile;
    return messageAuxDispatch(messages, btlGetActiveShareRating());
}

} /* extern "C" */
