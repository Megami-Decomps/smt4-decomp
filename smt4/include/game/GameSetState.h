#ifndef GAME_GAME_SET_STATE_H
#define GAME_GAME_SET_STATE_H

#include "shard/GameGlobals.h"

/* Enters game state `state` with its step counter cleared: the twins of its two users
 * call Apocalypse's gameStateChange. */
static __inline void gameSetState(s32 state)
{
    GameData *game = g_gameGlobals.data;
    game->unk10 = 0;
    game->activeState = state;
}

#endif
