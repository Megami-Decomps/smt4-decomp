/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_003ccaac` (_code @ 0x3ccaac, 0x23e0 bytes) from smt4_v1.2.0.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "battle/BattleUnitSlot.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlUnitTarget.h"

extern "C" {

int btlShowListedActionMessage(...);
int FUN_00227d18(void);
int resolveBattleValue(...);
int btlEffectFindSlotId(...);
int FUN_00227fac(void);
int FUN_002280b0(...);
int FUN_0023c0d0(...);
int btlAppendPendingCommand(...);
int btlUnitClearMatchingPairs(...);
int FUN_002551ac(...);
int btlQueueSkillReflectActions(...);
int FUN_0027e3e8(...);
int btlRollPassiveSkill(void);
int btlEntryGetHpDrainRate(...);
int btlEntryGetMpDrainRate(...);
int FUN_003d0ac8(...);
int btlReflectQueueTargetWithFollowup(...);
int VectorSignedToFloat(...);

int btlRollHit(...); // declcheck: local (kept as drafted until this unit is rewritten)
int FUN_00228930(...);
int mathScaleThreeHalves(...);
int btlRollCritical(unsigned int, unsigned int, unsigned int, int, int, int); // declcheck: local (kept as drafted until this unit is rewritten)
int frameRangeExtend(...);
int FUN_00229a3c(...);
int btlTargetSetFlag10(...);
int btlReflectInitKind9(...);
int btlReflectQueueTargetEntryAction(...);
int btlEntryBuildSummary(...);
int btlQueueKeyedScalarReflectAction(...);
int btlAdjustPropertyClamped(...);
int passiveSkillLookupRecord(void);
int skillDataFindById(void);
int FUN_003bcda0(int);
int btlGetAffinityRate(int, int);
int btlRollAilments(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlCalcHpChange(...); // declcheck: local (the raw calls below leave arguments out)
int btlCalcMpChange(...); // declcheck: local (the raw calls below leave arguments out)
int VectorUnsignedToFloat(unsigned int, int);

/* stack frame of param_12: 64 slot(s), 249 byte(s) */
typedef struct {
    unsigned int sp28; /* 0x28: local_28 */
    unsigned int sp2C; /* 0x2c: local_2c */
    unsigned int sp54; /* 0x54: local_54 */
    unsigned int sp58; /* 0x58: local_58 */
    unsigned int sp5C; /* 0x5c: local_5c */
    unsigned int sp60; /* 0x60: local_60 */
    unsigned int sp64; /* 0x64: local_64 */
    unsigned int sp68; /* 0x68: local_68 */
    unsigned int sp6C; /* 0x6c: local_6c */
    unsigned int sp70; /* 0x70: local_70 */
    unsigned int sp74; /* 0x74: local_74 */
    unsigned int sp78; /* 0x78: local_78 */
    unsigned int sp7C; /* 0x7c: local_7c */
    unsigned int sp80; /* 0x80: local_80 */
    unsigned int sp88; /* 0x88: local_88 */
    unsigned int sp8C; /* 0x8c: local_8c */
    unsigned int sp90; /* 0x90: local_90 */
    unsigned int sp94; /* 0x94: local_94 */
    unsigned int sp98; /* 0x98: local_98 */
    unsigned char sp9C; /* 0x9c: local_9c */
    unsigned int spA0; /* 0xa0: local_a0 */
    unsigned int spA4; /* 0xa4: local_a4 */
    unsigned int spA8; /* 0xa8: local_a8 */
    unsigned int spAC; /* 0xac: local_ac */
    unsigned int spB4; /* 0xb4: local_b4 */
    unsigned int spB8; /* 0xb8: local_b8 */
    unsigned int spC0; /* 0xc0: local_c0 */
    unsigned int spC4; /* 0xc4: local_c4 */
    unsigned int spCC; /* 0xcc: local_cc */
    unsigned int spD0; /* 0xd0: local_d0 */
    unsigned int spD4; /* 0xd4: local_d4 */
    unsigned int spDC; /* 0xdc: local_dc */
    unsigned int spE0; /* 0xe0: local_e0 */
    unsigned int spE4; /* 0xe4: local_e4 */
    unsigned int spE8; /* 0xe8: local_e8 */
    unsigned int spEC; /* 0xec: local_ec */
    unsigned int spF0; /* 0xf0: local_f0 */
    unsigned int spF8; /* 0xf8: local_f8 */
    unsigned int spFC; /* 0xfc: local_fc */
    unsigned int sp100; /* 0x100: local_100 */
    unsigned int sp104; /* 0x104: local_104 */
    unsigned int sp108; /* 0x108: local_108 */
    unsigned short sp128; /* 0x128: local_128 */
    unsigned short sp12A; /* 0x12a: local_12a */
    unsigned int sp130; /* 0x130: local_130 */
    unsigned int sp138; /* 0x138: local_138 */
    unsigned int sp13C; /* 0x13c: local_13c */
    unsigned int sp140; /* 0x140: local_140 */
    unsigned int sp144; /* 0x144: local_144 */
    unsigned int sp148; /* 0x148: local_148 */
    unsigned int sp14C; /* 0x14c: local_14c */
    unsigned int sp150; /* 0x150: local_150 */
    unsigned int sp154; /* 0x154: local_154 */
    unsigned int sp158; /* 0x158: local_158 */
    unsigned int sp15C; /* 0x15c: local_15c */
    unsigned int sp160; /* 0x160: local_160 */
    unsigned int sp164; /* 0x164: local_164 */
    unsigned int sp168; /* 0x168: local_168 */
    unsigned int sp16C; /* 0x16c: local_16c */
    unsigned int sp170; /* 0x170: local_170 */
    unsigned int sp174; /* 0x174: local_174 */
    unsigned int sp178; /* 0x178: local_178 */
    unsigned int sp17C; /* 0x17c: local_17c */
    unsigned int sp180; /* 0x180: local_180 */
} param_12_stack;

extern int g_btlAux; /* 0x435d18 */
extern unsigned int g_btlEvent; /* 0x435d48 */

/* Unsupported intrinsic, declaration required: VectorUnsignedToFloat (CALLOTHER). */
#ifndef ROMWRIGHT_PIECE_4_4_DEFINED
#define ROMWRIGHT_PIECE_4_4_DEFINED
#define romwright_piece_4_4(upper, lower) ((unsigned long long)(((unsigned long long)(unsigned int)(upper) << 32) | (unsigned int)(lower)))
#endif
/* Unsupported intrinsic, declaration required: NAN (FLOAT_NAN). */
/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
extern int valueRangeSameSide(int, int);
/* Supplied declaration required: btlShowListedActionMessage. */
/* Supplied declaration required: FUN_00227d18. */
/* Supplied declaration required: resolveBattleValue. */
extern int btlFindEffectValueByNamePrefix(int);
/* Supplied declaration required: btlEffectFindSlotId. */
extern int btlEffectFindNamedEntry(int, unsigned int);
/* Supplied declaration required: FUN_00227fac. */
/* Supplied declaration required: FUN_002280b0. */
extern int FUN_0022810c(int, unsigned int);
extern int FUN_002281a4(int);
/* Supplied declaration required: btlRollHit. */
extern int btlRollSmirk(int, unsigned int, unsigned int); // declcheck: local (kept as drafted until this unit is rewritten)
/* Supplied declaration required: FUN_00228930. */
/* Supplied declaration required: mathScaleThreeHalves. */
/* Supplied declaration required: btlRollCritical. */
/* Supplied declaration required: frameRangeExtend. */
/* Supplied declaration required: FUN_00229a3c. */
/* Supplied declaration required: btlTargetSetFlag10. */
/* Supplied declaration required: FUN_0023c0d0. */
/* Supplied declaration required: btlAppendPendingCommand. */
/* Supplied declaration required: btlUnitClearMatchingPairs. */
extern int FUN_0023c684(unsigned int);
extern int btlQueueParamLimitForKind(void);
/* Supplied declaration required: btlReflectInitKind9. */
extern int mapCategoryToDestinationGroup(void);
/* Supplied declaration required: btlReflectQueueTargetEntryAction. */
/* Supplied declaration required: btlEntryBuildSummary. */
extern int btlMainFindActiveEntry(int, int);
/* Supplied declaration required: btlQueueKeyedScalarReflectAction. */
/* Supplied declaration required: btlAdjustPropertyClamped. */
extern int battleGetEntryHalfword(int, unsigned int);
/* Supplied declaration required: FUN_002551ac. */
/* Supplied declaration required: btlQueueSkillReflectActions. */
/* Supplied declaration required: FUN_0027e3e8. */
/* Supplied declaration required: btlMainFindEntryByListedId. */
extern int FUN_0028299c(int);
/* Supplied declaration required: passiveSkillLookupRecord. */
extern int btlScriptUnitIsIncapacitated(int);
/* Supplied declaration required: skillDataFindById. */
extern int btlGetApplicableAilmentMask(unsigned int, unsigned int, int, int, unsigned int);
/* Supplied declaration required: FUN_003bcda0. */
/* Supplied declaration required: btlRollPassiveSkill. */
/* Supplied declaration required: btlGetAffinityRate. */
/* Supplied declaration required: btlRollAilments. */
/* Supplied declaration required: btlCalcHpChange. */
/* Supplied declaration required: btlCalcMpChange. */
/* Supplied declaration required: btlEntryGetHpDrainRate. */
/* Supplied declaration required: btlEntryGetMpDrainRate. */
extern int questGetCurrentRecordValue6(void);
/* Supplied declaration required: FUN_003d0ac8. */
extern int FUN_003dcad0(int);
/* Supplied declaration required: btlReflectQueueTargetWithFollowup. */


/* WARNING: Removing unreachable block (ram,0x003ce2e4) */

void FUN_003ccaac(int *param_1,unsigned int *param_2,unsigned int param_3,unsigned int param_4,unsigned int param_5,
                 unsigned int param_6,int param_7,int param_8,int param_9,unsigned int param_10,int param_11,
                 int *param_12)

{
/* irregular: 18 goto(s); irregular input(s): in_fpscr, in_s0; 42 native warning(s); review required */
  char temp_v0;
  unsigned short temp_v1;
  unsigned char temp_v2;
  short temp_v3;
  unsigned int temp_v4;
  int temp_v5;
  unsigned int temp_v6;
  int temp_v7;
  int temp_v8;
  unsigned int temp_v9;
  unsigned int *puVar11;
  unsigned int temp_v10;
  int temp_v11;
  int temp_v12;
  int temp_v13;
  int temp_v14;
  unsigned int temp_v15;
  unsigned int temp_v16;
  unsigned char temp_v17;
  unsigned char temp_v18;
  unsigned char temp_v19;
  unsigned int in_fpscr;
  float in_s0;
  float temp_v20;
  float temp_v21;
  float temp_v22;
  float temp_v23;
  unsigned long long temp_v24;
  unsigned int temp_v25;
  unsigned int temp_v26;
  unsigned char temp_v27 [2];
  short temp_v28;
  unsigned short temp_v29;
  unsigned int temp_v30;
  unsigned int temp_v31;
  unsigned int temp_v32;
  unsigned int temp_v33;
  int temp_v34;
  int temp_v35;
  unsigned int temp_v36;
  int temp_v37;
  int temp_v38;
  unsigned int temp_v39;
  int temp_v40;
  int temp_v41;
  int temp_v42;
  int temp_v43;
  int temp_v44;
  int temp_v45;
  unsigned int temp_v46;
  int temp_v47;
  int temp_v48;
  unsigned int *temp_v49;
  int temp_v50;
  int temp_v51;
  unsigned char temp_v52 [4];
  unsigned int temp_v53;
  int temp_v54;
  int temp_v55;
  unsigned int temp_v56;
  int temp_v57;
  int temp_v58;
  unsigned int temp_v59;
  unsigned int temp_v60;
  int temp_v61;
  int temp_v62;
  int temp_v63;
  int temp_v64;
  int temp_v65;
  int temp_v66;
  int temp_v67;
  unsigned int temp_v68;
  int temp_v69;
  int *piStack_34;
  unsigned int *puStack_30;
  unsigned int temp_v70;
  unsigned int temp_v71;
  
  temp_v20 = in_s0;
  piStack_34 = param_1;
  puStack_30 = param_2;
  temp_v70 = param_3;
  temp_v71 = param_4;
  skillDataFindById();
  temp_v54 = 1;
  temp_v55 = 0;
  temp_v45 = 0;
  temp_v42 = 0;
  temp_v18 = 0;
  temp_v50 = 0;
  temp_v44 = 0;
  temp_v34 = 0;
  temp_v48 = 0;
  temp_v51 = 0;
  temp_v30 = param_10;
  temp_v40 = param_8;
  temp_v41 = param_7;
  temp_v46 = param_2[0x165];
  temp_v53 = param_4;
  btlGetAffinityRate(param_7,param_8);
  temp_v20 = in_s0 * temp_v20;
  temp_v23 = 0.0f;
  temp_v4 = temp_v71;
  btlRollAilments(temp_v71,param_5,param_6,param_7,param_8,0);
  temp_v59 = temp_v4;
  temp_v38 = btlGetApplicableAilmentMask(temp_v71,param_6,param_7,param_8,0);
  temp_v32 = 0;
  temp_v16 = param_2[0x161];
  temp_v4 = temp_v71;
  btlRollCritical(temp_v71,param_5,param_6,param_7,param_8,0);
  if (temp_v70 == 1) {
    param_2[0x161] = temp_v16;
  }
  temp_v33 = temp_v4;
  if (temp_v4 != 1) {
    if (temp_v4 == 2) {
      FUN_003bcda0(param_7);
    }
  }
  else {
    mathScaleThreeHalves(param_7,1);
  }
  if (param_2[0xc] == 4) {
    temp_v4 = param_2[0x160];
    passiveSkillLookupRecord();
    if ((temp_v4 != 0) && (*(unsigned char *)(temp_v4 + 0x2d) != 0)) {
      temp_v21 = (float)VectorUnsignedToFloat
                                ((unsigned int)*(unsigned char *)(temp_v4 + 0x2d),(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v20 = temp_v20 * temp_v21 * 0.01f;
    }
  }
  temp_v17 = (*param_2 & 0x100) != 0;
  temp_v26 = 0x3f800000;
  if (temp_v17) {
    temp_v26 = 0x40400000;
  }
  temp_v52[0] = 0;
  temp_v25 = 0x3f800000;
  if (temp_v17) {
    temp_v25 = temp_v26;
  }
  temp_v24 = romwright_piece_4_4(0x40400000,temp_v25);
  temp_v58 = 0;
  temp_v56 = 0;
  temp_v57 = 0;
  if (temp_v70 != 1) {
    if (temp_v70 != 2) {
      if (temp_v70 != 3) {
        temp_v5 = FUN_0023c684(temp_v71);
        if ((temp_v5 != 0) && (((*(unsigned int *)(temp_v5 + 8) & 4) == 0 || (temp_v38 != 0)))) {
          FUN_00228930(param_1,param_8,3);
        }
      }
      else {
        temp_v5 = btlRollSmirk(param_8,3,temp_v33);
        if (temp_v5 != 0) {
          btlTargetSetFlag10(*param_1,param_8,1);
        }
        btlTargetSetFlag10(*param_1,param_7,0);
        temp_v54 = 0;
        temp_v59 = 0;
        param_9 = 1;
        temp_v58 = 0x10000;
      }
    }
    else {
      temp_v5 = btlRollSmirk(param_8,2,temp_v33);
      if (temp_v5 != 0) {
        btlTargetSetFlag10(*param_1,param_8,1);
      }
      btlTargetSetFlag10(*param_1,param_7,0);
      frameRangeExtend(param_1,param_2,param_8,temp_v30,0xf,0x1e);
      param_9 = 1;
      temp_v30 = temp_v30 + 0xd;
      temp_v59 = 0;
      temp_v54 = 0;
      temp_v55 = 1;
    }
  }
  else {
    puVar11 = (unsigned int *)*param_1;
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar11), param_8);
    if ((*puVar11 & 0x80000000) != 0) {
      temp_v57 = 1;
    }
    temp_v5 = btlRollSmirk(param_8,temp_v70,temp_v33);
    if (temp_v5 != 0) {
      btlTargetSetFlag10(*param_1,param_8,1);
    }
    btlTargetSetFlag10(*param_1,param_7,0);
    frameRangeExtend(param_1,param_2,param_8,temp_v30,0xf,0x1e);
    temp_v30 = temp_v30 + 0xd;
    temp_v54 = 0;
    param_9 = 1;
    temp_v4 = temp_v71;
    btlRollHit(temp_v71,param_5,(int)*(short *)(param_2[10] + 0x14c),param_7,param_7,0,0,temp_v52)
    ;
    if (temp_v53 != 0) {
      temp_v16 = 6;
      temp_v17 = (*(unsigned int *)(temp_v53 + 0x28) & 0x1ffff) >> 0xc != 6;
      if (temp_v17) {
        temp_v16 = 7;
      }
      if ((!temp_v17 || temp_v16 == (*(unsigned int *)(temp_v53 + 0x28) & 0x1ffff) >> 0xc) &&
         ((temp_v4 == 1 || temp_v4 == 2) || temp_v4 == 3)) {
        temp_v56 = 1;
      }
    }
    temp_v4 = temp_v71;
    btlRollAilments(temp_v71,param_5,param_6,param_7,param_7,0);
    temp_v59 = temp_v4;
    if (temp_v33 == 1) {
      mathScaleThreeHalves(param_7,0);
    }
    temp_v33 = 0;
    param_8 = param_7;
    FUN_00228930(param_1,param_8,3);
  }
  if ((((param_8 < 0x6d) &&
       ((*(unsigned int *)(*(int *)(*param_1 + 0x1fc0) +
                  *(short *)(*(int *)(*param_1 + 0x1e98) + param_8 * 0x114 + 0x60) * 0x288) & 0x40)
        != 0)) && (param_9 = 0, temp_v70 == 1)) && (temp_v40 < 0x6d)) {
    temp_v7 = FUN_002281a4(g_btlAux);
    temp_v5 = temp_v40;
    if (temp_v7 >= 0) {
      if ((*(unsigned int *)(*(int *)(*param_1 + 0x1e98) + temp_v40 * 0x114 + 0x50) & 0x400) == 0) {
        temp_v26 = 2;
      }
      else {
        temp_v26 = 0;
      }
      temp_v7 = FUN_0028299c(g_btlAux);
      temp_v8 = FUN_002281a4(g_btlAux);
      btlReflectInitKind9(temp_v8 + temp_v7 * param_11,param_2,*(int *)(*param_1 + 0x1e98) + temp_v5 * 0x114,0,
                   temp_v26);
      if (temp_v57 != 0) {
        temp_v5 = FUN_002281a4(g_btlAux);
        FUN_00229a3c(temp_v5 + temp_v7 * param_11,param_2,0,0x23,1);
      }
    }
    else {
      btlQueueKeyedScalarReflectAction(0,0,0x10001cd,0,1,0,0);
    }
  }
  temp_v61 = (int)param_2 + param_8 * 10 + 0x900;
  temp_v4 = (unsigned int)*(unsigned short *)((int)param_2 + param_8 * 10 + 0x9d0);
  if ((int)temp_v30 < (int)temp_v4) {
    temp_v30 = temp_v4;
  }
  temp_v60 = temp_v33;
  temp_v35 = 0;
  if (0 < param_9) {
    temp_v43 = param_8 * 0x45;
    temp_v63 = temp_v40 * 0x45;
    temp_v65 = param_8 * 0x114 + 0x5c;
    temp_v64 = temp_v40 * 0x114 + 0x50;
    temp_v47 = param_9 - 1;
    temp_v66 = param_8 * 0x114 + 0x50;
    temp_v62 = param_8 * 0x114 + 0x60;
LAB_003cd124:
    temp_v26 = 1;
    temp_v21 = temp_v20;
    btlEntryBuildSummary(temp_v27,*param_1,param_2[8]);
    temp_v18 = (temp_v59 & 2) != 0;
    temp_v4 = 1;
    btlCalcHpChange(1,temp_v71,param_5,param_6,param_7,param_8,param_9,temp_v33);
    temp_v6 = 0;
    btlCalcHpChange(0,temp_v71,param_5,param_6,param_7,param_8,param_9,temp_v33);
    temp_v16 = 1;
    temp_v36 = temp_v6;
    btlCalcMpChange(1,temp_v71,param_5,param_6,param_7,param_8,param_9);
    temp_v6 = 0;
    temp_v20 = temp_v21;
    temp_v5 = param_7;
    btlCalcMpChange(0,temp_v71,param_5,param_6,param_7,param_8,param_9);
    temp_v7 = *param_1;
    temp_v31 = temp_v6;
    if ((*(unsigned int *)(temp_v7 + 0x44a0) & 0x80000) != 0) {
      temp_v8 = (int)*(short *)(*(int *)(temp_v7 + 0x1e98) + temp_v62);
      if ((-1 < temp_v8) && ((*(unsigned int *)(*(int *)(temp_v7 + 0x1fc0) + temp_v8 * 0x288) & 0x10) != 0)) {
        if (-1 < (int)temp_v4) {
          temp_v4 = 1;
        }
        if (-1 < (int)temp_v16) {
          temp_v16 = 1;
        }
      }
    }
    else if ((*(unsigned int *)(temp_v7 + 0x44a8) & 0x20) != 0) {
      if (-1 < (int)temp_v4) {
        temp_v4 = 99999;
      }
      if (-1 < (int)temp_v36) {
        temp_v36 = 99999;
      }
      if (-1 < (int)temp_v16) {
        temp_v16 = 99999;
      }
      if (-1 < (int)temp_v6) {
        temp_v31 = 99999;
      }
    }
    else {
      temp_v9 = *(unsigned int *)(temp_v7 + 0x4a50);
      if (temp_v9 != 0) {
        if (-1 < (int)temp_v4) {
          temp_v4 = temp_v9;
        }
        if (-1 < (int)temp_v36) {
          temp_v36 = temp_v9;
        }
        if (-1 < (int)temp_v16) {
          temp_v16 = temp_v9;
        }
        if (-1 < (int)temp_v6) {
          temp_v31 = temp_v9;
        }
      }
    }
    if (temp_v55 != 0) {
      if (-1 < (int)temp_v4) {
        if (-1 < (int)temp_v36) {
          temp_v4 = temp_v36 + temp_v4;
        }
        temp_v36 = temp_v4;
        temp_v8 = (int)*(short *)(*(int *)(temp_v7 + 0x1e98) + temp_v62);
        if (-1 < temp_v8) {
          temp_v1 = *(unsigned short *)(*(int *)(temp_v7 + 0x1fc0) + temp_v8 * 0x288 + 0x1c6);
          temp_v18 = (temp_v1 & 8) != 0;
          temp_v4 = temp_v1 & 8;
          if (temp_v18) {
            temp_v4 = temp_v36;
          }
          if (temp_v18 && (int)temp_v4 >= 2) {
            temp_v36 = 1;
          }
        }
      }
      temp_v4 = 0xffffffff;
      if (-1 < (int)temp_v16) {
        if (-1 < (int)temp_v31) {
          temp_v16 = temp_v31 + temp_v16;
        }
        temp_v31 = temp_v16;
        temp_v8 = (int)*(short *)(*(int *)(temp_v7 + 0x1e98) + temp_v62);
        if (-1 < temp_v8) {
          temp_v1 = *(unsigned short *)(*(int *)(temp_v7 + 0x1fc0) + temp_v8 * 0x288 + 0x1c6);
          temp_v18 = (temp_v1 & 8) != 0;
          temp_v16 = temp_v1 & 8;
          if (temp_v18) {
            temp_v16 = temp_v31;
          }
          if (temp_v18 && (int)temp_v16 >= 2) {
            temp_v31 = 1;
          }
        }
      }
      temp_v16 = 0xffffffff;
      temp_v18 = 0;
    }
    else {
      if ((int)temp_v4 >= 100000) {
        temp_v4 = 99999;
      }
      if ((int)temp_v16 >= 100000) {
        temp_v16 = 99999;
      }
    }
    if (temp_v58 != 0x10000) {
      if ((0 < (int)temp_v4) && (temp_v7 = battleGetEntryHalfword(param_8,0x1c), 0 < temp_v7)) {
        temp_v4 = 0;
      }
    }
    else {
      temp_v4 = 0xffffffff;
      temp_v16 = temp_v4;
      if (temp_v18 != 0) {
        temp_v18 = 0;
      }
    }
    if (!(temp_v70 == 1 || temp_v70 == 2)) {
      if ((temp_v70 == 3) && (temp_v40 < 0x6d)) {
        temp_v8 = FUN_0022810c(g_btlAux,1);
        temp_v7 = FUN_0028299c(g_btlAux);
        temp_v7 = temp_v7 * (param_11 + temp_v35);
        btlAdjustPropertyClamped(temp_v40,1,1,0);
        temp_v5 = 4;
        temp_v7 = temp_v7 + temp_v8;
        btlReflectQueueTargetEntryAction(temp_v7,0,param_2,*(int *)(*param_1 + 0x1e98) + temp_v63 * 4,4);
        temp_v8 = btlScriptUnitIsIncapacitated(*param_1);
        if (temp_v8 != 0) {
          temp_v25 = 0x10001ea;
          temp_v5 = 1;
          btlQueueKeyedScalarReflectAction(temp_v7,0,temp_v25,0,1,0,0);
        }
      }
    }
    else if (temp_v40 < 0x6d) {
      temp_v7 = FUN_002281a4(g_btlAux);
      if (temp_v7 >= 0) {
        if ((*(unsigned int *)(*(int *)(*param_1 + 0x1e98) + temp_v64) & 0x400) == 0) {
          temp_v5 = 2;
        }
        else {
          temp_v5 = 0;
        }
        temp_v7 = FUN_0028299c(g_btlAux);
        temp_v7 = temp_v7 * (param_11 + temp_v35);
        temp_v8 = FUN_002281a4(g_btlAux);
        btlReflectInitKind9(temp_v8 + temp_v7,param_2,*(int *)(*param_1 + 0x1e98) + temp_v63 * 4);
        if ((temp_v70 == 1) && (temp_v57 != 0)) {
          temp_v8 = FUN_002281a4(g_btlAux);
          temp_v5 = 1;
          FUN_00229a3c(temp_v8 + temp_v7,param_2,0,0x23,1);
        }
      }
      else if (temp_v70 != 1) {
        if (temp_v70 == 2) {
          temp_v7 = 0;
          temp_v25 = 0x10001ce;
          temp_v5 = 1;
          btlQueueKeyedScalarReflectAction(temp_v7,0,temp_v25,0,1,0,0);
        }
      }
      else {
        temp_v5 = 1;
        btlQueueKeyedScalarReflectAction(0,0,0x10001cd,0,1,0,0);
      }
    }
    if ((temp_v56 != 0) && (temp_v40 < 0x6d)) {
      temp_v8 = FUN_0022810c(g_btlAux,1);
      temp_v7 = FUN_0028299c(g_btlAux);
      temp_v14 = param_11 + temp_v35;
      btlAdjustPropertyClamped(param_8,1,1,0);
      temp_v5 = 4;
      temp_v8 = temp_v8 + temp_v7 * temp_v14;
      btlReflectQueueTargetEntryAction(temp_v8,0,param_2,*(int *)(*param_1 + 0x1e98) + temp_v43 * 4,4);
      temp_v7 = btlScriptUnitIsIncapacitated(*param_1);
      if (temp_v7 != 0) {
        temp_v5 = 1;
        btlQueueKeyedScalarReflectAction(temp_v8,0,0x10001ea,0,1,0,0);
      }
    }
    temp_v67 = 0;
    if ((temp_v35 == temp_v47) && (temp_v6 = temp_v59, temp_v59 != 0)) {
      temp_v67 = 1;
      temp_v32 = temp_v6;
    }
    else if (-1 < (int)temp_v4 || -1 < (int)temp_v16) {
      temp_v6 = 0;
      temp_v67 = 1;
      temp_v32 = temp_v6;
    }
    if (temp_v18 != 1) {
      if (temp_v67 != 0) goto LAB_003cd76c;
    }
    else {
      temp_v32 = 0;
      temp_v67 = 1;
LAB_003cd76c:
      temp_v6 = temp_v70;
      if (temp_v70 == 0) {
        temp_v6 = (unsigned int)temp_v29;
      }
      if (temp_v70 == 0 && temp_v6 == 0) {
        temp_v50 = 1;
      }
      temp_v7 = FUN_0028299c(g_btlAux);
      temp_v7 = temp_v7 * (param_11 + temp_v35);
      if (param_2[0x166] == 1) {
        temp_v7 = FUN_0028299c(g_btlAux);
        temp_v7 = temp_v7 + *(int *)(*(int *)(*param_1 + 0x1e98) + temp_v65);
      }
      temp_v8 = btlScriptUnitIsIncapacitated(*param_1);
      if (temp_v8 != 0) {
        temp_v7 = 0;
      }
      FUN_002280b0(g_btlAux);
      if (temp_v18 != 1) {
        if (0 < (int)temp_v4) {
          if ((((int)(unsigned int)*(unsigned short *)(temp_v61 + 0xd4) <= (int)temp_v4) &&
              (temp_v8 = *(short *)(*(int *)(*param_1 + 0x1e98) + temp_v62) * 0x288 + 200,
              *(int *)(*(int *)(*param_1 + 0x1fc0) + temp_v8) == 0)) &&
             (temp_v14 = param_8, FUN_00227fac(), 0 < temp_v14)) {
            *(int *)(*(int *)(*param_1 + 0x1fc0) + temp_v8) = temp_v14;
            *(unsigned int *)(*param_1 + 0x44a4) = *(unsigned int *)(*param_1 + 0x44a4) | 2;
          }
LAB_003cd944:
          if (temp_v54 != 0) {
            temp_v6 = temp_v4;
            if ((int)(unsigned int)*(unsigned short *)(temp_v61 + 0xd4) < (int)temp_v4) {
              temp_v6 = (unsigned int)*(unsigned short *)(temp_v61 + 0xd4);
            }
            temp_v44 = temp_v6 + temp_v44;
          }
          btlEntryGetHpDrainRate(param_7,param_8);
          temp_v6 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v21 < temp_v23) << 0x1f) |
                  ((unsigned int)(temp_v21 == temp_v23) << 0x1e);
          in_fpscr = temp_v6 | ((unsigned int)((temp_v21 != temp_v21) || (temp_v23 != temp_v23)) << 0x1c);
          temp_v2 = (unsigned char)(temp_v6 >> 0x18);
          if (!(unsigned char)((temp_v2 >> 6) & 1) && temp_v2 >> 7 == ((unsigned char)(in_fpscr >> 0x1c) & 1)) {
            temp_v22 = (float)VectorSignedToFloat(temp_v4,(unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v21 = (float)(int)(temp_v22 * temp_v21);
            temp_v48 = (int)temp_v21 + temp_v48;
          }
          if ((*(unsigned int *)(*param_1 + 0x44a8) & 4) == 0) {
            temp_v8 = *(unsigned short *)(temp_v61 + 0xd4) - temp_v4;
            if (temp_v8 < 0) {
              temp_v8 = 0;
            }
            *(short *)(temp_v61 + 0xd4) = (short)temp_v8;
          }
          temp_v8 = btlUnitIsDeadAndUncopied((BtlMainState **)param_1, (BtlUnit *)param_2, param_8);
          if (temp_v8 != 0) {
            temp_v46 = param_2[0x165];
            temp_v18 = 1;
          }
        }
      }
      else {
        temp_v8 = *(short *)(*(int *)(*param_1 + 0x1e98) + temp_v62) * 0x288 + 200;
        if ((*(int *)(*(int *)(*param_1 + 0x1fc0) + temp_v8) == 0) &&
           (temp_v14 = param_8, FUN_00227fac(), 0 < temp_v14)) {
          temp_v18 = 0;
          if ((temp_v32 & 2) != 0) {
            temp_v32 = 0;
          }
          temp_v4 = (unsigned int)*(unsigned short *)(temp_v61 + 0xd4);
          *(int *)(*(int *)(*param_1 + 0x1fc0) + temp_v8) = temp_v14;
          temp_v8 = *param_1;
          temp_v26 = 0;
          *(unsigned int *)(temp_v8 + 0x44a4) = *(unsigned int *)(temp_v8 + 0x44a4) | 2;
          *(unsigned int *)(temp_v8 + 0x44a0) = *(unsigned int *)(temp_v8 + 0x44a0);
        }
        if (0 < (int)temp_v4) goto LAB_003cd944;
      }
      if (0 < (int)temp_v16) {
        if (temp_v54 != 0) {
          temp_v45 = temp_v45 + temp_v16;
        }
        btlEntryGetMpDrainRate(param_7,param_8);
        temp_v6 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v21 < temp_v23) << 0x1f) |
                ((unsigned int)(temp_v21 == temp_v23) << 0x1e);
        in_fpscr = temp_v6 | ((unsigned int)((temp_v21 != temp_v21) || (temp_v23 != temp_v23)) << 0x1c);
        temp_v2 = (unsigned char)(temp_v6 >> 0x18);
        if (!(unsigned char)((temp_v2 >> 6) & 1) && temp_v2 >> 7 == ((unsigned char)(in_fpscr >> 0x1c) & 1)) {
          temp_v22 = (float)VectorSignedToFloat(temp_v16,(unsigned char)(in_fpscr >> 0x16) & 3);
          temp_v51 = (int)(temp_v22 * temp_v21) + temp_v51;
        }
      }
      puVar11 = (unsigned int *)*param_1;
      if ((puVar11[0x112a] & 4) != 0 && temp_v18 != 0) {
        temp_v18 = 0;
      }
      btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar11), param_8);
      if (puVar11 == (unsigned int *)0x0) {
        temp_v68 = 0;
      }
      else {
        temp_v68 = 0;
        if ((*puVar11 & 0x400000) != 0 && temp_v18 != 0) {
          temp_v18 = 0;
        }
        if ((*puVar11 & 0x100) != 0) {
          temp_v68 = 1;
        }
      }
      temp_v49 = puVar11;
      temp_v8 = btlEffectFindNamedEntry(g_btlAux,temp_v68);
      if ((temp_v8 == 0) || (temp_v69 = temp_v7, *(short *)(temp_v8 + 0x12) != 4)) {
        temp_v69 = 0;
      }
      temp_v25 = 1;
      puVar11 = (unsigned int *)*param_1;
      btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar11), param_7);
      if ((*puVar11 & 0x20) != 0) {
        temp_v25 = 0;
      }
      if ((temp_v40 < 0x6d) && ((*temp_v49 & 0x40000000) != 0)) {
        temp_v8 = btlScriptUnitIsIncapacitated(*param_1);
        if (temp_v8 == 0) {
          btlAdjustPropertyClamped(param_8,1,1,0);
          if ((*(unsigned int *)(*(int *)(*param_1 + 0x1e98) + temp_v66) & 0x400) == 0) {
            temp_v10 = 2;
          }
          else {
            temp_v10 = 0;
          }
          temp_v5 = FUN_002280b0(g_btlAux);
          btlReflectInitKind9(temp_v5 + temp_v7 + 5,param_2,*(int *)(*param_1 + 0x1e98) + temp_v43 * 4,10,
                       temp_v10);
          temp_v8 = FUN_002280b0(g_btlAux);
          temp_v5 = 0;
          FUN_00229a3c(temp_v8 + temp_v7 + 10,param_2,0,0x22,0);
        }
        temp_v49[0x31] = 0;
        *temp_v49 = *temp_v49 & 0xbfffffff;
        temp_v49[1] = temp_v49[1];
      }
      if (((temp_v70 == 0) && ((temp_v49[1] & 1) == 0)) && ((*param_2 & 0x200) == 0)) {
        btlAdjustPropertyClamped(param_8,3,1,0,temp_v5,temp_v25);
        temp_v49[1] = temp_v49[1] | 1;
        *temp_v49 = *temp_v49;
      }
      if ((*(int *)(*param_1 + 0x48b8) != 0) && (*param_12 == 0)) {
        *param_12 = temp_v7;
      }
      temp_v8 = FUN_003dcad0(g_btlAux);
      temp_v8 = temp_v8 + temp_v7;
      temp_v10 = btlEffectFindSlotId(g_btlAux);
      temp_v14 = FUN_0022810c(g_btlAux,1);
      temp_v14 = temp_v14 + temp_v7;
      temp_v11 = btlFindEffectValueByNamePrefix(g_btlAux);
      temp_v11 = temp_v11 + temp_v7;
      temp_v12 = FUN_002280b0(g_btlAux);
      temp_v12 = temp_v12 + temp_v7;
      temp_v5 = g_btlAux;
      resolveBattleValue(g_btlAux,temp_v68);
      if (temp_v70 == 1) {
        temp_v15 = 2;
      }
      else {
        temp_v15 = 0;
      }
      temp_v13 = *(int *)(*param_1 + 0x1e98);
      FUN_002551ac(0,param_2,temp_v13 + temp_v43 * 4,temp_v33,temp_v4,temp_v16,0xffffffff,
                   *(unsigned short *)(temp_v61 + 0xd4),
                   (int)*(short *)(*(int *)(*param_1 + 0x1fc0) +
                                  *(short *)(temp_v13 + temp_v62) * 0x288 + 0x1b6),temp_v32,0,temp_v18,
                   temp_v46,1,temp_v15,temp_v5 + temp_v69,temp_v12,temp_v11,temp_v14,temp_v10,temp_v8,temp_v25,1,0,
                   temp_v26);
      btlAdjustPropertyClamped(param_8,2,temp_v4,0);
      if (temp_v16 == 0) {
        temp_v11 = 3;
        temp_v5 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(param_1)));
        temp_v8 = 0;
        temp_v14 = 0x85;
        do {
          temp_v12 = temp_v5 + temp_v8 * 8;
          if ((*(int *)(temp_v12 + 0x5a8) == param_8) && (*(int *)(temp_v12 + 0x5ac) == temp_v11)) {
            *(unsigned int *)(temp_v12 + 0x5a8) = 0xffffffff;
            *(unsigned int *)(temp_v12 + 0x5ac) = 0;
          }
          temp_v14 = temp_v14 - 1;
          temp_v8 = temp_v8 + 1;
        } while (temp_v14 != 0);
        temp_v26 = 2;
        temp_v5 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(param_1)));
        temp_v8 = 0;
        do {
          temp_v14 = temp_v5 + temp_v8 * 8;
          if ((*(int *)(temp_v14 + 0x5a8) < 0) && (*(int *)(temp_v14 + 0x5ac) == 0)) {
            *(int *)(temp_v5 + temp_v8 * 8 + 0x5a8) = param_8;
            *(unsigned int *)(temp_v14 + 0x5ac) = temp_v26;
            break;
          }
          temp_v8 = temp_v8 + 1;
        } while (temp_v8 < 0x85);
      }
      if (((temp_v59 & 2) != 0) && (temp_v5 = btlUnitIsDeadAndUncopied((BtlMainState **)param_1, (BtlUnit *)param_2, param_8), temp_v5 == 0)) {
        temp_v3 = 0;
        if (temp_v18 != 0) {
          temp_v3 = temp_v28;
        }
        if ((temp_v18 != 0 && temp_v3 != 6) && temp_v3 != 7) {
          temp_v5 = g_btlAux;
          resolveBattleValue(g_btlAux,temp_v68);
          FUN_00229a3c(temp_v5 + temp_v69,param_2,0,0x20,1);
        }
      }
      temp_v5 = FUN_002280b0(g_btlAux);
      temp_v16 = temp_v5 + temp_v7;
      if (temp_v5 + temp_v7 <= (int)param_2[7]) {
        temp_v16 = param_2[7];
      }
      param_2[7] = temp_v16;
      if (((temp_v49 != (unsigned int *)0x0) && ((*temp_v49 & 2) != 0 && 0 < (int)temp_v4)) &&
         (temp_v5 = questGetCurrentRecordValue6(), temp_v5 != 0)) {
        temp_v39 = (temp_v4 * temp_v5) / 100;
        temp_v5 = btlMainFindActiveEntry(*param_1,temp_v4 * temp_v5 * 0x51eb851f);
        if (temp_v5 != 0) {
          temp_v37 = *(int *)(*param_1 + 0x1e98) + *(short *)(temp_v5 + 8) * 0x114;
          temp_v14 = FUN_003dcad0(g_btlAux);
          temp_v14 = temp_v14 + temp_v7;
          temp_v26 = btlEffectFindSlotId(g_btlAux);
          temp_v11 = FUN_0022810c(g_btlAux,1);
          temp_v11 = temp_v11 + temp_v7;
          temp_v12 = btlFindEffectValueByNamePrefix(g_btlAux);
          temp_v12 = temp_v12 + temp_v7;
          temp_v13 = FUN_002280b0(g_btlAux);
          temp_v13 = temp_v13 + temp_v7;
          temp_v8 = g_btlAux;
          resolveBattleValue(g_btlAux,0);
          FUN_002551ac(0,param_2,temp_v37,0,temp_v39,0xffffffff,0xffffffff,
                       *(unsigned short *)((int)param_2 + *(short *)(temp_v37 + 0x62) * 10 + 0x9d4),
                       (int)*(short *)(temp_v5 + 0x1b6),0,0,0,0,1,0,temp_v8 + temp_v69,temp_v13,temp_v12,
                       temp_v11,temp_v26,temp_v14,0,1,0,1);
        }
      }
      if (temp_v18 != 1) {
        if ((*(unsigned int *)(*(int *)(*param_1 + 0x1e98) + temp_v43 * 4 + 0x50) & 0x400) != 0) {
          temp_v5 = (int)((float)((unsigned long long)temp_v24 >> 0x20) / (float)temp_v24);
          if (temp_v5 < 3) {
            temp_v5 = 3;
          }
          frameRangeExtend(param_1,param_2,param_8,temp_v30,temp_v5,temp_v5);
          temp_v30 = temp_v30 + temp_v5;
        }
      }
      else {
        temp_v5 = g_btlAux;
        resolveBattleValue(g_btlAux,temp_v68);
        temp_v8 = *(int *)(*param_1 + 0x1e98) + temp_v43 * 4;
        if (temp_v8 != 0) {
          temp_v5 = temp_v5 + *(int *)(temp_v8 + 0x5c) + temp_v30 + temp_v7 + 10;
        }
        frameRangeExtend(param_1,param_2,param_8,temp_v5,0x14,0x14);
        if ((*(unsigned int *)(*param_1 + 0x44a8) & 4) == 0) {
          *(unsigned short *)(temp_v61 + 0xd4) = 0;
        }
        temp_v30 = temp_v30 + 0xf;
      }
    }
    if (0 < (int)temp_v36) {
      temp_v42 = temp_v42 + temp_v36;
    }
    if (0 < (int)temp_v31) {
      temp_v34 = temp_v34 + temp_v31;
    }
    if (temp_v18 != 1) {
      if (temp_v67 == 0) {
        temp_v4 = temp_v36;
        if ((int)temp_v36 < 1) {
          temp_v4 = temp_v31;
        }
        if ((int)temp_v4 < 1) {
          temp_v17 = (temp_v29 != 4 && temp_v29 != 7) && temp_v29 != 9;
          if ((temp_v29 != 4 && temp_v29 != 7) && temp_v29 != 9) {
            temp_v17 = temp_v38 == 0;
          }
          if (temp_v17) {
            temp_v4 = temp_v59;
            if (temp_v59 == 0) {
              temp_v4 = temp_v56;
            }
            if ((temp_v59 == 0 && temp_v4 == 0) && (temp_v70 != 2 && temp_v70 != 3)) {
              temp_v5 = FUN_0022810c(g_btlAux,0);
              if (-1 < temp_v5) {
                temp_v7 = btlScriptUnitIsIncapacitated(*param_1);
                if (temp_v7 != 0) {
                  temp_v5 = 0;
                }
                temp_v7 = FUN_0028299c(g_btlAux);
                temp_v4 = temp_v5 + temp_v7 * (param_11 + temp_v35);
                btlReflectQueueTargetEntryAction(temp_v4,0,param_2,*(int *)(*param_1 + 0x1e98) + temp_v43 * 4,3);
                if ((int)temp_v4 <= (int)param_2[7]) {
                  temp_v4 = param_2[7];
                }
                param_2[7] = temp_v4;
              }
              temp_v33 = 4;
              btlTargetSetFlag10(*param_1,param_7,0);
              temp_v5 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(param_1)));
              temp_v7 = 0;
              goto LAB_003ce3ec;
            }
          }
        }
      }
      temp_v35 = temp_v35 + 1;
      if (param_9 <= temp_v35) goto LAB_003ce43c;
      if (0 < temp_v35) {
        temp_v4 = temp_v33;
        if (temp_v33 == 1) {
          temp_v4 = temp_v60;
        }
        if (temp_v33 == 1 && temp_v4 == 1) {
          temp_v33 = 0;
          mathScaleThreeHalves(param_7,0);
        }
      }
      goto LAB_003cd124;
    }
  }
  goto LAB_003ce43c;
  while (temp_v7 = temp_v7 + 1, temp_v7 < 0x85) {
LAB_003ce3ec:
    temp_v8 = temp_v5 + temp_v7 * 8;
    if ((*(int *)(temp_v8 + 0x5a8) < 0) && (*(int *)(temp_v8 + 0x5ac) == 0)) {
      *(int *)(temp_v5 + temp_v7 * 8 + 0x5a8) = param_8;
      *(unsigned int *)(temp_v8 + 0x5ac) = 1;
      break;
    }
  }
LAB_003ce43c:
  if (temp_v60 != 1) {
    if (temp_v33 == 2 || temp_v33 == 1) {
LAB_003ce46c:
      temp_v5 = btlRollSmirk(param_7,temp_v70,temp_v33);
      if (temp_v5 != 0) {
        btlTargetSetFlag10(*param_1,param_7,1);
      }
    }
  }
  else if (temp_v33 != 4) {
    temp_v33 = temp_v60;
    goto LAB_003ce46c;
  }
  if (((*(unsigned int *)(*param_1 + 0x44ac) & 1) != 0) &&
     (temp_v5 = btlRollSmirk(param_7,temp_v70,temp_v33), temp_v5 != 0)) {
    btlTargetSetFlag10(*param_1,param_7,1);
  }
  temp_v17 = temp_v33 != 5;
  temp_v4 = temp_v33;
  if (temp_v17) {
    temp_v4 = temp_v53;
  }
  temp_v19 = temp_v4 != 0;
  if (temp_v17 && temp_v19) {
    temp_v4 = (unsigned int)*(unsigned char *)(temp_v4 + 0x44);
  }
  if ((temp_v17 && temp_v19) && temp_v4 != 0) {
    btlUnitClearMatchingPairs(param_1,param_8,3);
  }
  temp_v4 = temp_v30;
  param_2[0x162] = temp_v44 + param_2[0x162];
  param_2[0x163] = param_2[0x163] + temp_v45;
  if (temp_v18 == 0) {
    temp_v5 = temp_v42;
    if (temp_v42 < 1) {
      temp_v5 = temp_v34;
    }
    if (temp_v5 < 1) {
      temp_v5 = temp_v38;
    }
    if (temp_v5 != 0) {
      if (temp_v42 < 0) {
        temp_v42 = -1;
      }
      if (temp_v34 < 0) {
        temp_v34 = -1;
      }
      temp_v5 = FUN_0028299c(g_btlAux);
      temp_v5 = temp_v5 * param_11;
      temp_v26 = btlEffectFindSlotId(g_btlAux);
      temp_v7 = FUN_0022810c(g_btlAux,1);
      temp_v8 = btlFindEffectValueByNamePrefix(g_btlAux);
      btlQueueSkillReflectActions(0,param_2,*(int *)(*param_1 + 0x1e98) + param_8 * 0x114,0,temp_v42,temp_v34,
                   0xffffffff,temp_v38,temp_v8 + temp_v5,temp_v7 + temp_v5,temp_v26,0,0);
      if (0 < temp_v42) {
        FUN_0023c0d0(param_1,param_2,param_8,temp_v42);
      }
      frameRangeExtend(param_1,param_2,param_8,temp_v30,0xf,0x14);
      temp_v7 = FUN_0022810c(g_btlAux,1);
      temp_v16 = temp_v7 + temp_v5;
      if (temp_v7 + temp_v5 <= (int)param_2[7]) {
        temp_v16 = param_2[7];
      }
      param_2[7] = temp_v16;
      temp_v30 = temp_v30 + 0xf;
    }
    if (param_8 < 0x6d) {
      temp_v16 = 0;
      if (temp_v53 != 0) {
        temp_v16 = temp_v70;
      }
      if ((temp_v53 != 0 && temp_v16 != 2) && temp_v16 != 3) {
        if ((*(char *)(temp_v53 + 0x23) != '\x04') && (*(char *)(temp_v53 + 0x32) == '\0')) {
          temp_v0 = *(char *)(temp_v53 + 0x33);
          temp_v17 = temp_v0 == '\0';
          if (temp_v17) {
            temp_v0 = *(char *)(temp_v53 + 0x34);
          }
          if ((temp_v17 && temp_v0 == '\0') && ((*(unsigned char *)(temp_v53 + 0x35) & 2) == 0))
          goto LAB_003ce96c;
        }
        temp_v26 = btlEffectFindSlotId(g_btlAux);
        temp_v5 = btlFindEffectValueByNamePrefix(g_btlAux);
        temp_v5 = temp_v5 + temp_v30;
        temp_v7 = btlFindEffectValueByNamePrefix(g_btlAux);
        btlReflectQueueTargetWithFollowup(temp_v7 + temp_v30,param_2,temp_v71,
                     *(int *)(*param_1 + 0x1e98) + param_8 * 0x114,temp_v5,temp_v26);
        frameRangeExtend(param_1,param_2,param_8,temp_v30,10,0xf);
        puVar11 = (unsigned int *)*param_1;
        btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar11), param_8);
        temp_v16 = temp_v53;
        if (*(char *)(temp_v53 + 0x23) != '\x04') {
          temp_v17 = 1;
          if (*(char *)(temp_v53 + 0x32) != '\0') {
            if (*(char *)(temp_v53 + 0x32) >= '\0') {
              temp_v5 = btlQueueParamLimitForKind();
              temp_v7 = battleGetEntryHalfword(param_8,7);
              if (temp_v5 == temp_v7) {
LAB_003ce7e4:
                temp_v17 = 0;
                goto LAB_003ce7e8;
              }
            }
            else {
              temp_v5 = mapCategoryToDestinationGroup();
              temp_v7 = battleGetEntryHalfword(param_8,7);
              if (temp_v5 == temp_v7) goto LAB_003ce7e4;
            }
          }
          else {
LAB_003ce7e8:
            temp_v0 = *(char *)(temp_v16 + 0x33);
            if (temp_v0 != '\0') {
              if (temp_v0 >= '\x01') {
                temp_v5 = btlQueueParamLimitForKind();
                temp_v7 = battleGetEntryHalfword(param_8,10);
                if (temp_v5 == temp_v7) {
LAB_003ce844:
                  temp_v17 = 0;
                  goto LAB_003ce848;
                }
              }
              else {
                temp_v5 = mapCategoryToDestinationGroup();
                temp_v7 = battleGetEntryHalfword(param_8,10);
                if (temp_v5 == temp_v7) goto LAB_003ce844;
              }
            }
            else {
LAB_003ce848:
              temp_v0 = *(char *)(temp_v16 + 0x34);
              if (temp_v0 != '\0') {
                if (temp_v0 >= '\x01') {
                  temp_v5 = btlQueueParamLimitForKind();
                  temp_v7 = battleGetEntryHalfword(param_8,0xb);
                  if (temp_v5 == temp_v7) {
LAB_003ce8b0:
                    btlUnitClearMatchingPairs(param_1,param_8,3);
                    FUN_00228930(param_1,param_8,2);
                    if ((puVar11 != (unsigned int *)0x0) && ((*puVar11 & 0x20) != 0)) {
                      btlUnitClearMatchingPairs(param_1,param_8,2);
                    }
                  }
                }
                else {
                  temp_v5 = mapCategoryToDestinationGroup();
                  temp_v7 = battleGetEntryHalfword(param_8,0xb);
                  if (temp_v5 == temp_v7) goto LAB_003ce8b0;
                }
              }
              else if (!temp_v17) goto LAB_003ce8b0;
            }
          }
        }
        temp_v5 = FUN_0023c684(temp_v71);
        if (((temp_v5 != 0) && ((*(unsigned int *)(temp_v5 + 8) & 2) != 0 && puVar11 != (unsigned int *)0x0)) &&
           ((*puVar11 & 0x20) != 0)) {
          btlUnitClearMatchingPairs(param_1,param_8,3);
        }
        temp_v5 = btlFindEffectValueByNamePrefix(g_btlAux);
        temp_v16 = param_2[7];
        if ((int)param_2[7] < (int)(temp_v5 + temp_v30)) {
          temp_v16 = temp_v5 + temp_v30;
        }
        param_2[7] = temp_v16;
        temp_v30 = temp_v30 + 10;
      }
    }
  }
LAB_003ce96c:
  temp_v5 = param_7 * 0x45;
  temp_v8 = param_7 * 0x114 + 0x60;
  temp_v7 = temp_v48;
  if (temp_v48 < 1) {
    temp_v7 = temp_v51;
  }
  if ((0 < temp_v7) && (temp_v54 != 0)) {
    temp_v14 = 10;
    temp_v7 = temp_v4 + 5;
    if (temp_v48 < 1) {
      temp_v48 = -1;
    }
    if (temp_v51 < 1) {
      temp_v51 = -1;
    }
    temp_v11 = btlScriptUnitIsIncapacitated(*param_1);
    if (temp_v11 != 0) {
      temp_v14 = 0;
    }
    temp_v11 = (int)*(short *)(*(int *)(*param_1 + 0x1e98) + temp_v8);
    if ((-1 < temp_v11) &&
       ((*(unsigned short *)(*(int *)(*param_1 + 0x1fc0) + temp_v11 * 0x288 + 0x1c6) & 8) != 0)) {
      if (temp_v48 >= 2) {
        temp_v48 = 1;
      }
      if (temp_v51 >= 2) {
        temp_v51 = 1;
      }
    }
    temp_v11 = btlEffectFindSlotId(g_btlAux);
    temp_v11 = temp_v11 + temp_v14;
    temp_v12 = FUN_0022810c(g_btlAux,1);
    temp_v13 = btlFindEffectValueByNamePrefix(g_btlAux);
    btlQueueSkillReflectActions(temp_v30 + temp_v14,param_2,*(int *)(*param_1 + 0x1e98) + temp_v5 * 4,2,temp_v48,
                 temp_v51,0xffffffff,0,temp_v13 + temp_v14,temp_v12 + temp_v14,temp_v11,0,0);
    if (0 < temp_v48) {
      FUN_0023c0d0(param_1,param_2,param_7,temp_v48);
    }
    frameRangeExtend(param_1,param_2,param_7,temp_v7,0xf,0x14);
    temp_v5 = FUN_0022810c(g_btlAux,1);
    temp_v4 = temp_v5 + temp_v14;
    if (temp_v5 + temp_v14 <= (int)param_2[7]) {
      temp_v4 = param_2[7];
    }
    param_2[7] = temp_v4;
  }
  if (((temp_v18 == 0) && (temp_v50 != 0)) && (param_2[0xc] == 0)) {
    temp_v5 = btlUnitIsDeadAndUncopied((BtlMainState **)param_1, (BtlUnit *)param_2, param_7);
    if (temp_v5 == 0) {
      puVar11 = (unsigned int *)*param_1;
      btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar11), param_8);
      if ((((*(unsigned short *)((int)puVar11 + 0x1c6) & 0x1c0) == 0) &&
          (((*puVar11 & 2) == 0 || (temp_v5 = questCurrentIsFlagged(), temp_v5 == 0)))) &&
         (temp_v5 = param_8, btlRollPassiveSkill(), temp_v5 != 0)) {
        temp_v7 = *(int *)(*param_1 + 0x1e98);
        btlAppendPendingCommand(*param_1,4,(int)*(short *)(temp_v7 + param_8 * 0x114 + 0x60),
                     (int)*(short *)(temp_v7 + temp_v8),temp_v5);
      }
    }
    FUN_003d0ac8(param_1,param_2,param_8,param_7);
  }
  if (param_8 < 0x6d) {
    FUN_00227d18();
  }
  if (temp_v18 == 1) {
    temp_v5 = g_btlAux;
    resolveBattleValue(g_btlAux,0);
    btlShowListedActionMessage(param_1,param_2,param_8,temp_v5,0);
    temp_v5 = *param_1;
    temp_v7 = (int)*(short *)(*(int *)(temp_v5 + 0x1e98) + param_8 * 0x114 + 0x60);
    if ((*(unsigned int *)(*(int *)(temp_v5 + 0x1fc0) + temp_v7 * 0x288) & 0x10) != 0) {
      if (*(int *)(temp_v5 + 0xb8) == 1) {
        if (temp_v70 == 1) goto LAB_003cecbc;
        *(unsigned int *)(temp_v5 + 0x88) = 0xd;
      }
      temp_v16 = *(unsigned int *)(*param_1 + 0xb8);
      temp_v4 = temp_v16;
      if (temp_v16 == 2) {
        temp_v4 = temp_v32;
      }
      if (temp_v16 == 2 && temp_v4 == 0) {
        *(unsigned int *)(*param_1 + 0x88) = 0xd;
      }
    }
LAB_003cecbc:
    temp_v5 = FUN_0027e3e8(g_btlEvent,*(int *)(*param_1 + 0x1e98) + param_8 * 0x114,1);
    if (temp_v5 != 0) {
      FUN_0027e3e8(g_btlEvent,*(int *)(*param_1 + 0x1e98) + param_8 * 0x114,0);
    }
    else if ((*(unsigned int *)(*(int *)(*param_1 + 0x1fc0) + temp_v7 * 0x288) & 0x10) != 0) {
      *(unsigned char *)(param_2 + 0x167) = 1;
    }
  }
  if (temp_v70 != 0) {
    if (temp_v70 != 1) {
      if (temp_v70 != 2) {
        if (temp_v70 != 3) {
          return;
        }
        temp_v5 = valueRangeSameSide(temp_v41,temp_v40);
        temp_v4 = param_2[4];
        if (temp_v5 != 0) {
joined_r0x003cee28:
          temp_v16 = 0;
          if ((int)temp_v4 < 0) {
            temp_v4 = temp_v16;
          }
        }
        else {
          temp_v16 = 6;
          if ((int)temp_v4 < 6) {
            temp_v4 = temp_v16;
          }
        }
      }
      else {
        temp_v5 = valueRangeSameSide(temp_v41,temp_v40);
        temp_v4 = param_2[4];
        if (temp_v5 != 0) goto joined_r0x003cee28;
        temp_v16 = 8;
        if ((int)temp_v4 < 8) {
          temp_v4 = temp_v16;
        }
      }
    }
    else {
      temp_v5 = valueRangeSameSide(temp_v41,temp_v40);
      temp_v4 = param_2[4];
      if (temp_v5 != 0) goto joined_r0x003cee28;
      temp_v16 = 7;
      if ((int)temp_v4 < 7) {
        temp_v4 = temp_v16;
      }
    }
  }
  else {
    switch(temp_v33) {
    case 0:
    case 3:
      temp_v4 = param_2[4];
      goto joined_r0x003cee28;
    case 1:
      temp_v4 = param_2[4];
      temp_v16 = 3;
      if ((int)temp_v4 < 3) {
        temp_v4 = temp_v16;
      }
      break;
    case 2:
      temp_v4 = param_2[4];
      temp_v16 = 2;
      if ((int)temp_v4 < 2) {
        temp_v4 = temp_v16;
      }
      break;
    case 4:
      temp_v4 = param_2[4];
      temp_v16 = 4;
      if ((int)temp_v4 < 4) {
        temp_v4 = temp_v16;
      }
      break;
    default:
      return;
    }
  }
  param_2[4] = temp_v4;
  return;
}

} /* extern "C" */
