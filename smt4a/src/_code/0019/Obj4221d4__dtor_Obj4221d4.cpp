#include "classes/Obj4221d4.h"

extern "C" void aocPackageReleaseResources(Obj4221d4 *, s32);
extern "C" void asdMemFree(void *);
extern "C" void asdOperatorDeleteB(void *);

Obj4221d4::~Obj4221d4()
{
    aocPackageReleaseResources(this, 1);
    if (bufferC != NULL) {
        asdOperatorDeleteB(bufferC);
        bufferC = NULL;
    }
    if (bufferB != NULL) {
        asdMemFree(bufferB);
        bufferB = NULL;
    }
    if (bufferA != NULL) {
        asdMemFree(bufferA);
        bufferA = NULL;
    }
}
