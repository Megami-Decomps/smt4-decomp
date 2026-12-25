/* The flags of a battle entry (BtlEntry.flags, BtlCombatantEntryA.flags). Both games use the same values: Shin Megami
 * Tensei IV tests them as constants, Apocalypse reads them from the constants behind g_btlAction (BtlActionGlobalsA). */
#ifndef BATTLE_BTLENTRYFLAGS_H
#define BATTLE_BTLENTRYFLAGS_H

#define BTL_ENTRY_FLAG_ACTIVE     0x001
#define BTL_ENTRY_FLAG_PLAYER     0x002 /* the hero: attacks with the player's sword and gun */
#define BTL_ENTRY_FLAG_DEMON      0x008 /* one of the party's demons */
#define BTL_ENTRY_FLAG_ENEMY      0x010 /* fights against the party (clear: the party and its guest) */
#define BTL_ENTRY_FLAG_GUEST      0x020 /* the guest fighting beside the party */
#define BTL_ENTRY_FLAG_BLOCKED    0x040
#define BTL_ENTRY_FLAG_TARGETABLE 0x400 /* the pending action can reach it (btlSelectTargetByRule marks these) */

#endif
