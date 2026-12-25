#include "nn/err/Fatal.h"
/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_00129de4` (_code @ 0x129de4, 0x4a4 bytes) from smt4_v1.2.0.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"

extern "C" {

int FUN_0013a354(void);
int FUN_0013b658(void);
int FUN_0013b690(void);
int FUN_0013b85c(void);
int FUN_0013b88c(void);
int FUN_002ad234(void);
int FUN_002b563c(int, int, int, int, int);
int FUN_002b5904(int);
int appletSetUnlockFlag(unsigned int);
int FUN_002c12d0(void);
int appletSetSleepQueryState(...); // declcheck: local (romwright prototype; the shared declaration in nn/applet/SleepQuery.h does not compile here)
int nn_applet_CTR_detail_CancelParameter(int, int, int);
int nn_applet_CTR_detail_ReplySleepQueryToManager(int); // declcheck: local (romwright prototype; the shared declaration in nn/applet/SleepQuery.h does not compile here)
int software_interrupt(int);

typedef int romwright_code(...);
/* stack frame of void: 7 slot(s), 28 byte(s) */
typedef struct {
    unsigned int sp24; /* 0x24: local_24 */
    unsigned int sp28; /* 0x28: local_28 */
    unsigned int sp2C; /* 0x2c: local_2c */
    unsigned int sp30; /* 0x30: local_30 */
    unsigned int sp38; /* 0x38: local_38 */
    unsigned int sp3C; /* 0x3c: local_3c */
    unsigned int sp40; /* 0x40: local_40 */
} void_stack;

extern unsigned int DAT_0042c000; /* 0x42c000 */
extern signed char g_appletSleepAllowed; /* 0x44e3b0 */
extern int g_appletFirstHook; /* 0x44e3b4 */
extern romwright_code *g_appletHandler0; /* 0x44e3bc */
extern romwright_code *g_appletHandler1; /* 0x44e3c0 */
extern romwright_code *g_appletHandler2; /* 0x44e3c4 */
extern romwright_code *g_appletHandler3; /* 0x44e3c8 */
extern romwright_code *g_appletHandler4; /* 0x44e3cc */
extern romwright_code *g_appletHandler5; /* 0x44e3d0 */
extern romwright_code *g_appletHandler6; /* 0x44e3d4 */
extern romwright_code *g_appletHandler7; /* 0x44e3d8 */
extern romwright_code *g_appletHandler8; /* 0x44e3dc */
extern romwright_code *g_appletHandler9; /* 0x44e3e0 */
extern romwright_code *g_appletHandler10; /* 0x44e3e4 */
extern romwright_code *g_appletHandler12; /* 0x44e3ec */
extern unsigned int g_appletArgument0; /* 0x44e3fc */
extern unsigned int g_appletArgument1; /* 0x44e400 */
extern unsigned int g_appletArgument2; /* 0x44e404 */
extern unsigned int g_appletArgument3; /* 0x44e408 */
extern unsigned int g_appletArgument4; /* 0x44e40c */
extern unsigned int g_appletArgument5; /* 0x44e410 */
extern unsigned int g_appletArgument6; /* 0x44e414 */
extern unsigned int g_appletArgument7; /* 0x44e418 */
extern unsigned int g_appletArgument8; /* 0x44e41c */
extern unsigned int g_appletArgument9; /* 0x44e420 */
extern unsigned int g_appletArgument10; /* 0x44e424 */
extern unsigned int g_appletArgument12; /* 0x44e42c */
extern unsigned int g_appletSleepCriticalSection; /* 0x4c644c */

/* Unsupported intrinsic, declaration required: software_interrupt (CALLOTHER). */
/* Supplied declaration required: FUN_0013a354. */
extern int FUN_0013b648(void);
/* Supplied declaration required: FUN_0013b658. */
extern int FUN_0013b680(void);
/* Supplied declaration required: FUN_0013b690. */
extern int FUN_0013b82c(void);
/* Supplied declaration required: FUN_0013b85c. */
/* Supplied declaration required: FUN_0013b88c. */
/* Supplied declaration required: FUN_002ad234. */
/* Supplied declaration required: FUN_002b563c. */
/* Supplied declaration required: FUN_002b5904. */
/* Supplied declaration required: appletSetUnlockFlag. */
extern int FUN_002bc7e4(void);
/* Supplied declaration required: FUN_002c12d0. */
/* Supplied declaration required: appletSetSleepQueryState. */
/* Supplied declaration required: errThrowFatal. */
extern int FUN_002c55b4(void);
extern int appletIsExitRequested(void);
/* Supplied declaration required: nn_applet_CTR_detail_CancelParameter. */
extern unsigned int nn_applet_CTR_detail_Glance(unsigned int, unsigned int *, unsigned char *, unsigned int, int *, unsigned int);
extern void nn_applet_CTR_detail_ReplySleepNotificationCompleteToManager(void);
/* Supplied declaration required: nn_applet_CTR_detail_ReplySleepQueryToManager. */
extern void nn_os_CriticalSection_Enter(unsigned int);
extern void nn_os_CriticalSection_Leave(unsigned int);


unsigned int FUN_00129de4(void)

{
/* irregular: 1 goto(s); 15 native warning(s); review required */
  int temp_v0;
  int temp_v1;
  unsigned int temp_v2;
  unsigned int temp_v3;
  unsigned int temp_v4;
  int temp_v5;
  int temp_v6;
  int temp_v7;
  unsigned int temp_v8;
  unsigned int temp_v9 [2];
  
  temp_v0 = FUN_002ad234();
  temp_v1 = FUN_0013b648();
  if (temp_v1 != 0) {
    if (g_appletHandler9 != (romwright_code *)0x0) {
      (*g_appletHandler9)(g_appletArgument9);
    }
    FUN_0013b658();
  }
  temp_v1 = appletIsExitRequested();
  if (temp_v1 != 0) {
    if (g_appletHandler12 == (romwright_code *)0x0) {
      return 1;
    }
    (*g_appletHandler12)(g_appletArgument12);
    return 1;
  }
  if ((temp_v0 == 1) || (temp_v0 == 2)) {
    temp_v0 = FUN_002bc7e4();
    temp_v2 = FUN_002ad234();
    FUN_0013b88c();
    if (((g_appletHandler0 == (romwright_code *)0x0) ||
        (temp_v1 = (*g_appletHandler0)(g_appletArgument0,temp_v0,temp_v2), temp_v1 != 0)) &&
       ((temp_v0 != 0 && (temp_v0 = FUN_002c12d0(), temp_v0 == 0)))) {
      appletSetUnlockFlag(temp_v2);
      temp_v0 = FUN_002c12d0();
      if (temp_v0 != 1) {
        FUN_002c12d0();
      }
    }
    return 0;
  }
  temp_v0 = FUN_0013b82c();
  if (temp_v0 == 0) {
    temp_v0 = FUN_0013b680();
    if (temp_v0 != 0) {
      if (g_appletHandler10 != (romwright_code *)0x0) {
        (*g_appletHandler10)(g_appletArgument10);
      }
      FUN_0013b690();
      return 1;
    }
    temp_v2 = 1;
    temp_v6 = 0;
    temp_v3 = nn_applet_CTR_detail_Glance
                      ((unsigned int)&temp_v7,temp_v9,(unsigned char *)&DAT_0042c000,0x1000,(int *)&temp_v8,(unsigned int)&temp_v6);
    if ((int)temp_v3 < 0) {
      errThrowFatal(temp_v3,0x12a13c);
    }
    temp_v0 = temp_v6;
    if (temp_v9[0] != 2) {
      if (temp_v9[0] != 5) {
        if (temp_v9[0] != 8) {
          if (temp_v9[0] == 9) {
            FUN_002b5904(1);
            if (g_appletHandler4 != (romwright_code *)0x0) {
              (*g_appletHandler4)(g_appletArgument4);
            }
            temp_v2 = 0;
          }
        }
        else {
          if (g_appletHandler3 != (romwright_code *)0x0) {
            (*g_appletHandler3)(g_appletArgument3);
          }
          FUN_002b5904(0);
          temp_v2 = 0;
        }
      }
      else {
        nn_applet_CTR_detail_CancelParameter(1,temp_v7,0);
        if (g_appletHandler2 != (romwright_code *)0x0) {
          (*g_appletHandler2)(g_appletArgument2,temp_v7,&DAT_0042c000,temp_v8,temp_v0);
        }
        temp_v2 = 0;
      }
    }
    else {
      temp_v5 = 0;
      temp_v4 = DAT_0042c000;
      if (temp_v8 < 0x20) {
        temp_v4 = 0;
      }
      temp_v2 = 0;
      if (g_appletHandler1 != (romwright_code *)0x0) {
        (*g_appletHandler1)(g_appletArgument1,temp_v4,&temp_v5);
      }
      nn_applet_CTR_detail_CancelParameter(1,temp_v7,0);
      FUN_002b563c(temp_v7,3,0,0,temp_v5);
    }
    if (temp_v6 == 0) {
      return temp_v2;
    }
    software_interrupt(0x23);
    return temp_v2;
  }
  temp_v0 = FUN_0013b82c();
  if (temp_v0 != 1) {
    if (temp_v0 != 2) {
      if (temp_v0 != 3) {
        if (((temp_v0 == 4) && (g_appletHandler6 != (romwright_code *)0x0)) &&
           ((temp_v0 = appletIsExitRequested(), temp_v0 == 0 && (temp_v0 = FUN_002c55b4(), temp_v0 == 0)))) {
          (*g_appletHandler6)(g_appletArgument6);
        }
      }
      else {
        FUN_0013a354();
        if (((g_appletHandler8 != (romwright_code *)0x0) && (temp_v0 = appletIsExitRequested(), temp_v0 == 0)) &&
           (temp_v0 = FUN_002c55b4(), temp_v0 == 0)) {
          (*g_appletHandler8)(g_appletArgument8);
        }
        temp_v2 = 5;
        appletSetSleepQueryState(temp_v2);
      }
    }
    else {
      appletSetSleepQueryState(4);
      if (((g_appletHandler7 != (romwright_code *)0x0) && (temp_v0 = appletIsExitRequested(), temp_v0 == 0)) &&
         (temp_v0 = FUN_002c55b4(), temp_v0 == 0)) {
        (*g_appletHandler7)(g_appletArgument7);
      }
      nn_os_CriticalSection_Enter((unsigned int)&g_appletSleepCriticalSection);
      for (temp_v0 = g_appletFirstHook; temp_v0 != 0; temp_v0 = *(int *)(temp_v0 + 4)) {
        if (*(romwright_code **)(temp_v0 + 8) != (romwright_code *)0x0) {
          (**(romwright_code **)(temp_v0 + 8))();
        }
      }
      nn_os_CriticalSection_Leave((unsigned int)&g_appletSleepCriticalSection);
      nn_applet_CTR_detail_ReplySleepNotificationCompleteToManager();
    }
  }
  else {
    temp_v1 = appletIsExitRequested();
    temp_v0 = 0;
    if (temp_v1 == 0) {
      temp_v1 = FUN_002c55b4();
      if (temp_v1 == 0) {
        if (g_appletHandler5 != (romwright_code *)0x0) {
          temp_v0 = (*g_appletHandler5)(g_appletArgument5);
        }
        if ((g_appletSleepAllowed != '\0') || (temp_v1 = FUN_002bc7e4(), temp_v1 == 0)) goto LAB_00129f70;
        temp_v0 = 0;
      }
      temp_v2 = 3;
    }
    else {
LAB_00129f70:
      if (temp_v0 == 0) {
        temp_v2 = 3;
        appletSetSleepQueryState(temp_v2);
        nn_applet_CTR_detail_ReplySleepQueryToManager(temp_v0);
        FUN_0013b85c();
        return 0;
      }
      if (temp_v0 != 1) {
        if (temp_v0 != 2) {
          FUN_0013b85c();
          return 0;
        }
        temp_v2 = 1;
        appletSetSleepQueryState(temp_v2);
        FUN_0013b85c();
        return 0;
      }
      temp_v2 = 2;
    }
    appletSetSleepQueryState(temp_v2);
    nn_applet_CTR_detail_ReplySleepQueryToManager(temp_v0);
  }
  FUN_0013b85c();
  return 0;
}

} /* extern "C" */
