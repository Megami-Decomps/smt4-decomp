/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_002f8edc` (_code @ 0x2f8edc, 0x160 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "battle/BtlMainAccess.h"
#include "romwright_types.h"
#include "battle/BtlGlobals.h"

extern "C" {

int btlSlotManagerResetStates(void);
int bitsAt60Set(...);
int btlQueueActionMessage(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlQueueKeyedScalarReflectAction(...);
int btlReflectCreateKind10(...);
int btlQueueUniqueScalarAction(...);
int btlQueueHit(int, unsigned int, int, int, int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int); // declcheck: local (kept as drafted until this unit is rewritten)

/* stack frame of void: 18 slot(s), 72 byte(s) */
typedef struct {
    unsigned int sp20; /* 0x20: local_20 */
    unsigned int sp24; /* 0x24: local_24 */
    unsigned int sp28; /* 0x28: local_28 */
    unsigned int sp2C; /* 0x2c: local_2c */
    unsigned int sp34; /* 0x34: local_34 */
    unsigned int sp38; /* 0x38: local_38 */
    unsigned int sp3C; /* 0x3c: local_3c */
    unsigned int sp40; /* 0x40: local_40 */
    unsigned int sp44; /* 0x44: local_44 */
    unsigned int sp48; /* 0x48: local_48 */
    unsigned int sp4C; /* 0x4c: local_4c */
    unsigned int sp54; /* 0x54: local_54 */
    unsigned int sp58; /* 0x58: local_58 */
    unsigned int sp60; /* 0x60: local_60 */
    unsigned int sp64; /* 0x64: local_64 */
    unsigned int sp68; /* 0x68: local_68 */
    unsigned int sp6C; /* 0x6c: local_6c */
    unsigned int sp70; /* 0x70: local_70 */
} void_stack;

extern unsigned int g_btlScriptUnit; /* 0x57113c */

/* Supplied declaration required: btlGetMainState. */
extern int gameGetSlotRecord(int);
extern int scrGetArg(unsigned int);
/* Supplied declaration required: btlSlotManagerResetStates. */
/* Supplied declaration required: btlMainFindEntryByListedId. */
/* Supplied declaration required: bitsAt60Set. */
/* Supplied declaration required: btlQueueActionMessage. */
/* Supplied declaration required: btlQueueKeyedScalarReflectAction. */
/* Supplied declaration required: btlReflectCreateKind10. */
/* Supplied declaration required: btlQueueUniqueScalarAction. */
/* Supplied declaration required: btlQueueHit. */


unsigned int FUN_002f8edc(void)

{
/* irregular: 9 native warning(s); review required */
  int temp_v0;
  unsigned int temp_v1;
  int temp_v2;
  int temp_v3;
  
  temp_v0 = scrGetArg(0);
  temp_v1 = reinterpret_cast<unsigned int>(btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit)));
  if (temp_v0 < 0x6d) {
    temp_v2 = reinterpret_cast<int>(btlGetMainState());
    temp_v3 = *(int *)(temp_v2 + 0x1ed4) + temp_v0 * 0x1d0;
    temp_v2 = reinterpret_cast<int>(btlGetMainState());
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainStateA *>(temp_v2), temp_v0);
    reinterpret_cast<int>(btlGetMainState());
    btlSlotManagerResetStates();
    btlQueueHit(0,temp_v1,0,temp_v3,0,*(unsigned int *)(temp_v2 + 0x25c),0xffffffff,0xffffffff,
                 *(unsigned int *)(temp_v2 + 600),*(unsigned int *)(temp_v2 + 0x25c),0,0,1,0,0,0,0,0,0,0,1,0
                 ,1,1,0,1);
    btlQueueKeyedScalarReflectAction(0x19,temp_v1,temp_v3,0);
  }
  else {
    temp_v0 = gameGetSlotRecord(temp_v0 - 0x6d);
    *(unsigned short *)(temp_v0 + 0x2a) = 0;
    bitsAt60Set(temp_v0,1);
    btlQueueUniqueScalarAction(0,temp_v1,0xf);
  }
  btlQueueActionMessage(0,temp_v1,0x10000cd,1,0,0,0);
  btlReflectCreateKind10(0,temp_v1,0,1,2,0xb4,3);
  return 1;
}

} /* extern "C" */
