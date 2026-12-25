#include "shard/Shard0033.h"
#include "game/GameGlobalsRef.h"

extern "C" {

/* Classifies the current session's interaction and display state (1, 2 or 3). */
u32 FUN_00334044()
{
    u32 result;
    if (g_gameGlobals.instance->unk2018 == 3 || g_gameGlobals.instance->unk2018 == 5
        || g_gameGlobals.instance->unk2018 == 6 || g_gameGlobals.instance->unk2018 == 7
        || g_gameGlobals.instance->unk2018 == 9 || g_gameGlobals.instance->unk2018 == 10
        || g_gameGlobals.instance->unk2018 == 12) {
        result = 1;
    } else if (g_gameGlobals.instance->unk2018 == 13) {
        result = 2;
    } else {
        if (g_gameGlobals.instance->unk2017 == 0) {
            if (g_gameGlobals.instance->unk1381 == 0) {
                result = 3;
            } else {
                result = 2;
            }
        } else if (g_gameGlobals.instance->unk2017 == 4) {
            result = 2;
        } else if (g_gameGlobals.instance->unk2017 == 7) {
            if (g_gameGlobals.instance->sessionDisplay.active != 0) {
                result = 3;
            } else {
                result = 2;
            }
        } else if (g_gameGlobals.instance->unk2017 == 9 || g_gameGlobals.instance->unk2017 == 10) {
            result = 2;
        } else if (g_gameGlobals.instance->unk2017 == 11 || g_gameGlobals.instance->unk2017 == 12
                   || g_gameGlobals.instance->unk2017 == 8) {
            result = 2;
        } else if (g_gameGlobals.instance->unk2017 == 15) {
            result = 1;
        } else if (g_gameGlobals.instance->unk2017 == 14) {
            if (g_gameGlobals.instance->unk1381 == 0) {
                result = 3;
            } else {
                result = 2;
            }
        } else if (g_gameGlobals.instance->unk1381 == 0
                   && g_gameGlobals.instance->sessionDisplay.active != 0) {
            result = 3;
        } else {
            result = 2;
        }
    }
    return result;
}
}
