#include "battle/BtlTalkModule.h"

extern "C" {

void *dataTableFileGetTable(void *file, u32 index);

void *btlTalkGetQuestions(BtlTalkA *talk)
{
    if (talk->questionFile != NULL) {
        return dataTableFileGetTable(talk->questionFile, 0);
    }
    return NULL;
}

} /* extern "C" */
