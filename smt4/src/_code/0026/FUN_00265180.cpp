/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_00265180` (_code @ 0x265180, 0x9e8 bytes) from smt4_v1.2.0.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "map/LmapMainGlobals.h"

extern "C" {

int CONCAT44(...);
int orientedBoundsUpdateAxes(float *);
int lmapSlotSetVisible(int, int);
int nn_math_ARMv6_MTX33CopyAsm(float *, float *);
int nn_math_ARMv6_MTX44MultAsm(float *, int, int);

/* stack frame of void: 68 slot(s), 272 byte(s) */
typedef struct {
    unsigned int sp68; /* 0x68: local_68 */
    unsigned int sp6C; /* 0x6c: local_6c */
    unsigned int sp74; /* 0x74: local_74 */
    unsigned int sp80; /* 0x80: local_80 */
    unsigned int spA4; /* 0xa4: local_a4 */
    unsigned int spAC; /* 0xac: local_ac */
    unsigned int spF8; /* 0xf8: local_f8 */
    unsigned int spFC; /* 0xfc: local_fc */
    unsigned int sp100; /* 0x100: local_100 */
    unsigned int sp104; /* 0x104: local_104 */
    unsigned int sp108; /* 0x108: local_108 */
    unsigned int sp10C; /* 0x10c: local_10c */
    unsigned int sp114; /* 0x114: local_114 */
    unsigned int sp118; /* 0x118: local_118 */
    unsigned int sp11C; /* 0x11c: local_11c */
    unsigned int sp120; /* 0x120: local_120 */
    unsigned int sp124; /* 0x124: local_124 */
    unsigned int sp128; /* 0x128: local_128 */
    unsigned int sp12C; /* 0x12c: local_12c */
    unsigned int sp130; /* 0x130: local_130 */
    unsigned int sp134; /* 0x134: local_134 */
    unsigned int sp138; /* 0x138: local_138 */
    unsigned int sp13C; /* 0x13c: local_13c */
    unsigned int sp140; /* 0x140: local_140 */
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
    unsigned int sp184; /* 0x184: local_184 */
    unsigned int sp188; /* 0x188: local_188 */
    unsigned int sp18C; /* 0x18c: local_18c */
    unsigned int sp190; /* 0x190: local_190 */
    unsigned int sp194; /* 0x194: local_194 */
    unsigned int sp198; /* 0x198: local_198 */
    unsigned int sp19C; /* 0x19c: local_19c */
    unsigned int sp1A0; /* 0x1a0: local_1a0 */
    unsigned int sp1A4; /* 0x1a4: local_1a4 */
    unsigned int sp1A8; /* 0x1a8: local_1a8 */
    unsigned int sp1AC; /* 0x1ac: local_1ac */
    unsigned int sp1B0; /* 0x1b0: local_1b0 */
    unsigned int sp1B4; /* 0x1b4: local_1b4 */
    unsigned int sp1B8; /* 0x1b8: local_1b8 */
    unsigned int sp1BC; /* 0x1bc: local_1bc */
    unsigned int sp1C0; /* 0x1c0: local_1c0 */
    unsigned int sp1C4; /* 0x1c4: local_1c4 */
    unsigned int sp1C8; /* 0x1c8: local_1c8 */
    unsigned int sp1CC; /* 0x1cc: local_1cc */
    unsigned int sp1D0; /* 0x1d0: local_1d0 */
    unsigned int sp1D4; /* 0x1d4: local_1d4 */
    unsigned int sp1D8; /* 0x1d8: local_1d8 */
    unsigned int sp1DC; /* 0x1dc: local_1dc */
    unsigned int sp1E0; /* 0x1e0: local_1e0 */
    unsigned int sp1E8; /* 0x1e8: local_1e8 */
    unsigned int sp1EC; /* 0x1ec: local_1ec */
    unsigned int sp20C; /* 0x20c: local_20c */
    unsigned int sp210; /* 0x210: local_210 */
    unsigned int sp218; /* 0x218: local_218 */
} void_stack;

extern unsigned int DAT_00476630; /* 0x476630 */
extern float DAT_004efd48; /* 0x4efd48 */
extern float DAT_004efd4c; /* 0x4efd4c */
extern float DAT_004efd50; /* 0x4efd50 */
extern float DAT_004efd54; /* 0x4efd54 */
extern float DAT_004efd58; /* 0x4efd58 */
extern float DAT_004efd5c; /* 0x4efd5c */
extern float DAT_004efd60; /* 0x4efd60 */
extern float DAT_004efd64; /* 0x4efd64 */
extern float DAT_004efd68; /* 0x4efd68 */

#ifndef ROMWRIGHT_SQRT_4_DEFINED
#define ROMWRIGHT_SQRT_4_DEFINED
double sqrt(double);
static float romwright_sqrt_4(float value)
{
    return (float)sqrt((double)value);
}
#endif
/* Unsupported intrinsic, declaration required: CONCAT44 (PIECE). */
/* Supplied declaration required: orientedBoundsUpdateAxes. */
/* Supplied declaration required: lmapSlotSetVisible. */
extern int __cxa_guard_acquire(unsigned int *);
extern int asdCameraGetSavedRenderPairs(void);
/* Supplied declaration required: nn_math_ARMv6_MTX33CopyAsm. */
/* Supplied declaration required: nn_math_ARMv6_MTX44MultAsm. */


void FUN_00265180(void)

{
/* irregular: 5 native warning(s); review required */
  float temp_v0;
  float temp_v1;
  float temp_v2;
  float temp_v3;
  float temp_v4;
  int temp_v5;
  int temp_v6;
  float temp_v7;
  float temp_v8;
  float temp_v9;
  float temp_v10;
  float temp_v11;
  float temp_v12;
  float temp_v13;
  float temp_v14;
  float temp_v15;
  float temp_v16;
  float temp_v17;
  unsigned long long temp_v18;
  float temp_v19;
  float temp_v20;
  float temp_v21;
  unsigned long long temp_v22;
  float temp_v23;
  float temp_v24;
  float temp_v25;
  unsigned long long temp_v26;
  float temp_v27;
  float temp_v28;
  unsigned long long temp_v29;
  float temp_v30;
  float temp_v31;
  float temp_v32;
  float temp_v33;
  float temp_v34;
  float temp_v35;
  float temp_v36;
  unsigned long long temp_v37;
  float temp_v38;
  float temp_v39;
  unsigned long long temp_v40;
  float temp_v41;
  float temp_v42;
  float temp_v43;
  float temp_v44;
  float temp_v45;
  float temp_v46;
  float temp_v47;
  float temp_v48;
  float temp_v49;
  float temp_v50;
  float temp_v51;
  float temp_v52;
  float temp_v53;
  float temp_v54;
  float temp_v55;
  float temp_v56;
  float temp_v57 [13];
  float temp_v58;
  float temp_v59;
  float temp_v60;
  float temp_v61 [13];
  float temp_v62;
  float temp_v63;
  float temp_v64;
  float temp_v65;
  float temp_v66;
  float temp_v67;
  unsigned int temp_v68;
  unsigned int uStack_110;
  float temp_v69;
  unsigned int temp_v70;
  unsigned int temp_v71;
  float temp_v72;
  float temp_v73;
  float temp_v74;
  float temp_v75;
  float temp_v76;
  int temp_v77;
  float temp_v78;
  float temp_v79;
  unsigned int temp_v80;
  
  temp_v77 = ((int)g_lmapMainState);
  if (((int)g_lmapMainState) != 0) {
    if (*(int *)(((int)g_lmapMainState) + 0xa9c) != 0) {
      temp_v5 = asdCameraGetSavedRenderPairs();
      temp_v16 = 0.0f;
      temp_v61[0] = 1.0f;
      temp_v61[1] = 1.0f;
      temp_v61[2] = 0.0f;
      temp_v61[3] = 1.0f;
      temp_v61[4] = -1.0f;
      temp_v61[5] = 0.0f;
      temp_v61[8] = 0.0f;
      temp_v61[6] = -1.0f;
      temp_v61[7] = 1.0f;
      temp_v61[9] = -1.0f;
      temp_v61[10] = -1.0f;
      temp_v61[0xb] = 0.0f;
      temp_v57[0] = 1.0f;
      temp_v57[1] = 1.0f;
      temp_v57[2] = -1.0f;
      temp_v57[3] = 1.0f;
      temp_v57[4] = -1.0f;
      temp_v57[5] = -1.0f;
      temp_v57[6] = -1.0f;
      temp_v57[7] = 1.0f;
      temp_v57[8] = -1.0f;
      temp_v57[9] = -1.0f;
      temp_v57[10] = -1.0f;
      temp_v57[0xb] = -1.0f;
      nn_math_ARMv6_MTX44MultAsm(&temp_v41,temp_v5 + 0xa8,temp_v5 + 0x68);
      temp_v67 = temp_v46 * temp_v51;
      temp_v69 = temp_v46 * temp_v52;
      temp_v36 = temp_v45 * temp_v51;
      temp_v13 = temp_v48 * temp_v51;
      temp_v58 = temp_v48 * temp_v49;
      temp_v59 = temp_v46 * temp_v49;
      temp_v64 = temp_v47 * temp_v50;
      temp_v66 = temp_v45 * temp_v52;
      temp_v14 = (((((temp_v67 * temp_v56 + temp_v47 * temp_v52 * temp_v54 +
                   temp_v48 * temp_v50 * temp_v55) * temp_v41 +
                   temp_v42 *
                   (temp_v66 * temp_v55 + temp_v47 * temp_v49 * temp_v56 + temp_v13 * temp_v53)
                   + temp_v43 *
                     (temp_v45 * temp_v50 * temp_v56 + temp_v69 * temp_v53 +
                     temp_v58 * temp_v54) +
                  temp_v44 * (temp_v36 * temp_v54 + temp_v59 * temp_v55 + temp_v64 * temp_v53))
                 - temp_v41 * (temp_v69 * temp_v55 + temp_v64 * temp_v56 + temp_v13 * temp_v54))
                - temp_v42 *
                  (temp_v36 * temp_v56 + temp_v47 * temp_v52 * temp_v53 + temp_v58 * temp_v55))
               - temp_v43 *
                 (temp_v66 * temp_v54 + temp_v59 * temp_v56 + temp_v48 * temp_v50 * temp_v53)
               ) - temp_v44 *
                   (temp_v45 * temp_v50 * temp_v55 + temp_v67 * temp_v53 +
                   temp_v47 * temp_v49 * temp_v54);
      if (temp_v14 != temp_v16) {
        temp_v65 = temp_v48 * temp_v54 - temp_v46 * temp_v56;
        temp_v33 = temp_v49 * temp_v56 - temp_v52 * temp_v53;
        temp_v19 = temp_v47 * temp_v56 - temp_v48 * temp_v55;
        temp_v23 = temp_v45 * temp_v56 - temp_v48 * temp_v53;
        temp_v39 = temp_v51 * temp_v54 - temp_v50 * temp_v55;
        temp_v57[0xc] = temp_v51 * temp_v56 - temp_v52 * temp_v55;
        temp_v17 = temp_v51 * temp_v53 - temp_v49 * temp_v55;
        temp_v14 = 1.0f / temp_v14;
        temp_v27 = temp_v45 * temp_v54 - temp_v46 * temp_v53;
        temp_v30 = temp_v46 * temp_v57[0xc];
        temp_v35 = temp_v45 * temp_v39;
        temp_v15 = temp_v50 * temp_v53 - temp_v49 * temp_v54;
        temp_v21 = temp_v46 * temp_v55 - temp_v47 * temp_v54;
        temp_v7 = temp_v50 * temp_v56 - temp_v52 * temp_v54;
        temp_v24 = temp_v46 * temp_v17;
        temp_v0 = temp_v43 * temp_v15;
        temp_v66 = (temp_v41 * temp_v57[0xc] - temp_v43 * temp_v33) - temp_v44 * temp_v17;
        temp_v32 = temp_v45 * temp_v7;
        temp_v31 = temp_v47 * temp_v33;
        temp_v1 = temp_v47 * temp_v7;
        temp_v28 = temp_v43 * temp_v7;
        temp_v2 = temp_v46 * temp_v33;
        temp_v33 = temp_v42 * temp_v33;
        temp_v16 = temp_v44 * temp_v39;
        temp_v25 = temp_v47 * temp_v53 - temp_v45 * temp_v55;
        temp_v8 = temp_v44 * temp_v15;
        temp_v4 = temp_v43 * temp_v27;
        temp_v7 = temp_v41 * temp_v7;
        temp_v20 = temp_v64 - temp_v46 * temp_v51;
        temp_v3 = temp_v48 * temp_v39;
        temp_v11 = temp_v47 * temp_v15;
        temp_v13 = temp_v13 - temp_v47 * temp_v52;
        temp_v12 = temp_v58 - temp_v45 * temp_v52;
        temp_v9 = temp_v59 - temp_v45 * temp_v50;
        temp_v46 = temp_v66 * temp_v14;
        temp_v10 = temp_v69 - temp_v48 * temp_v50;
        temp_v36 = temp_v36 - temp_v47 * temp_v49;
        temp_v34 = temp_v43 * temp_v12;
        temp_v38 = temp_v44 * temp_v9;
        temp_v9 = temp_v43 * temp_v9;
        temp_v51 = ((temp_v44 * temp_v27 - temp_v41 * temp_v65) - temp_v42 * temp_v23) * temp_v14;
        temp_v47 = ((temp_v43 * temp_v23 + temp_v44 * temp_v25) - temp_v41 * temp_v19) * temp_v14;
        temp_v23 = temp_v43 * temp_v10;
        temp_v43 = (temp_v42 * temp_v19 + temp_v43 * temp_v65 + temp_v44 * temp_v21) * temp_v14;
        temp_v19 = temp_v44 * temp_v36;
        temp_v45 = ((temp_v31 + temp_v48 * temp_v17) - temp_v45 * temp_v57[0xc]) * temp_v14;
        temp_v49 = ((temp_v32 - temp_v2) - temp_v48 * temp_v15) * temp_v14;
        temp_v53 = ((temp_v35 - temp_v24) + temp_v11) * temp_v14;
        temp_v54 = ((temp_v42 * temp_v17 - temp_v0) - temp_v41 * temp_v39) * temp_v14;
        temp_v55 = ((-temp_v4 - temp_v41 * temp_v21) - temp_v42 * temp_v25) * temp_v14;
        temp_v44 = (temp_v42 * temp_v13 + temp_v23 + temp_v44 * temp_v20) * temp_v14;
        temp_v48 = ((temp_v34 + temp_v19) - temp_v41 * temp_v13) * temp_v14;
        temp_v52 = ((temp_v38 - temp_v41 * temp_v10) - temp_v42 * temp_v12) * temp_v14;
        temp_v56 = ((-temp_v9 - temp_v41 * temp_v20) - temp_v42 * temp_v36) * temp_v14;
        temp_v41 = ((temp_v30 - temp_v1) - temp_v3) * temp_v14;
        temp_v42 = ((temp_v28 + temp_v16) - temp_v42 * temp_v57[0xc]) * temp_v14;
        temp_v50 = ((temp_v33 + temp_v8) - temp_v7) * temp_v14;
      }
      temp_v14 = 1.0f;
      temp_v5 = 0;
      do {
        temp_v16 = temp_v61[temp_v5 * 3 + 1];
        temp_v36 = temp_v61[temp_v5 * 3 + 2];
        temp_v8 = temp_v61[temp_v5 * 3];
        temp_v6 = temp_v5 + 1;
        temp_v13 = 1.0f / (temp_v54 * temp_v16 + temp_v55 * temp_v36 + temp_v56 + temp_v53 * temp_v8);
        temp_v61[temp_v5 * 3] =
             (temp_v42 * temp_v16 + temp_v43 * temp_v36 + temp_v44 + temp_v41 * temp_v8) * temp_v13;
        temp_v61[temp_v5 * 3 + 1] =
             (temp_v46 * temp_v16 + temp_v47 * temp_v36 + temp_v48 + temp_v45 * temp_v8) * temp_v13;
        temp_v61[temp_v5 * 3 + 2] =
             (temp_v50 * temp_v16 + temp_v51 * temp_v36 + temp_v52 + temp_v49 * temp_v8) * temp_v13;
        temp_v16 = temp_v57[temp_v5 * 3 + 1];
        temp_v8 = temp_v57[temp_v5 * 3];
        temp_v36 = temp_v57[temp_v5 * 3 + 2];
        temp_v13 = 1.0f / (temp_v54 * temp_v16 + temp_v55 * temp_v36 + temp_v56 + temp_v53 * temp_v8);
        temp_v57[temp_v5 * 3] =
             (temp_v42 * temp_v16 + temp_v43 * temp_v36 + temp_v44 + temp_v41 * temp_v8) * temp_v13;
        temp_v57[temp_v5 * 3 + 1] =
             (temp_v46 * temp_v16 + temp_v47 * temp_v36 + temp_v48 + temp_v45 * temp_v8) * temp_v13;
        temp_v57[temp_v5 * 3 + 2] =
             (temp_v50 * temp_v16 + temp_v51 * temp_v36 + temp_v52 + temp_v49 * temp_v8) * temp_v13;
        temp_v5 = temp_v6;
      } while (temp_v6 < 4);
      temp_v36 = temp_v61[0] - temp_v57[0];
      temp_v13 = temp_v61[1] - temp_v57[1];
      temp_v16 = temp_v61[2] - temp_v57[2];
      temp_v11 = temp_v16 * (temp_v57[3] - temp_v57[0]) - temp_v36 * (temp_v57[5] - temp_v57[2]);
      temp_v19 = temp_v13 * (temp_v57[5] - temp_v57[2]) - temp_v16 * (temp_v57[4] - temp_v57[1]);
      temp_v8 = temp_v36 * (temp_v57[4] - temp_v57[1]) - temp_v13 * (temp_v57[3] - temp_v57[0]);
      temp_v23 = 1.0f / romwright_sqrt_4(temp_v19 * temp_v19 + temp_v11 * temp_v11 + temp_v8 * temp_v8);
      temp_v18 = CONCAT44(temp_v11 * temp_v23,temp_v8 * temp_v23);
      temp_v24 = (temp_v57[7] - temp_v57[1]) * temp_v16 - (temp_v57[8] - temp_v57[2]) * temp_v13;
      temp_v13 = (temp_v57[6] - temp_v57[0]) * temp_v13 - (temp_v57[7] - temp_v57[1]) * temp_v36;
      temp_v36 = (temp_v57[8] - temp_v57[2]) * temp_v36 - (temp_v57[6] - temp_v57[0]) * temp_v16;
      temp_v22 = CONCAT44(temp_v19 * temp_v23 * temp_v57[0] + temp_v11 * temp_v23 * temp_v57[1] +
                        temp_v8 * temp_v23 * temp_v57[2],temp_v19 * temp_v23);
      temp_v16 = 1.0f / romwright_sqrt_4(temp_v24 * temp_v24 + temp_v36 * temp_v36 + temp_v13 * temp_v13);
      temp_v26 = CONCAT44(temp_v36 * temp_v16,temp_v13 * temp_v16);
      temp_v23 = temp_v24 * temp_v16 * temp_v57[0] + temp_v36 * temp_v16 * temp_v57[1] +
               temp_v13 * temp_v16 * temp_v57[2];
      temp_v8 = (temp_v61[10] - temp_v61[4]) * (temp_v57[5] - temp_v61[5]) -
              (temp_v61[0xb] - temp_v61[5]) * (temp_v57[4] - temp_v61[4]);
      temp_v13 = (temp_v61[0xb] - temp_v61[5]) * (temp_v57[3] - temp_v61[3]) -
               (temp_v61[9] - temp_v61[3]) * (temp_v57[5] - temp_v61[5]);
      temp_v11 = (temp_v61[9] - temp_v61[3]) * (temp_v57[4] - temp_v61[4]) -
               (temp_v61[10] - temp_v61[4]) * (temp_v57[3] - temp_v61[3]);
      temp_v36 = 1.0f / romwright_sqrt_4(temp_v8 * temp_v8 + temp_v13 * temp_v13 + temp_v11 * temp_v11);
      temp_v5 = 0;
      temp_v40 = CONCAT44(temp_v8 * temp_v36,temp_v13 * temp_v36);
      temp_v78 = temp_v8 * temp_v36 * temp_v61[3] + temp_v13 * temp_v36 * temp_v61[4] +
                 temp_v11 * temp_v36 * temp_v61[5];
      temp_v8 = (temp_v57[8] - temp_v61[8]) * (temp_v61[9] - temp_v61[6]) -
              (temp_v57[6] - temp_v61[6]) * (temp_v61[0xb] - temp_v61[8]);
      temp_v75 = (temp_v57[7] - temp_v61[7]) * (temp_v61[0xb] - temp_v61[8]) -
                 (temp_v57[8] - temp_v61[8]) * (temp_v61[10] - temp_v61[7]);
      temp_v76 = (temp_v57[6] - temp_v61[6]) * (temp_v61[10] - temp_v61[7]) -
                 (temp_v57[7] - temp_v61[7]) * (temp_v61[9] - temp_v61[6]);
      temp_v13 = 1.0f / romwright_sqrt_4(temp_v75 * temp_v75 + temp_v8 * temp_v8 + temp_v76 * temp_v76);
      temp_v75 = temp_v75 * temp_v13;
      temp_v76 = temp_v76 * temp_v13;
      temp_v79 = temp_v75 * temp_v61[6] + temp_v8 * temp_v13 * temp_v61[7] + temp_v76 * temp_v61[8];
      if (0 < *(int *)(*(int *)(temp_v77 + 0xa9c) + 4)) {
        temp_v19 = 0.0f;
        temp_v29 = CONCAT44(temp_v24 * temp_v16,0x3f000000);
        temp_v37 = CONCAT44(temp_v11 * temp_v36,0x3fb504f3);
        temp_v60 = temp_v59;
        do {
          temp_v36 = temp_v19;
          temp_v61[0xc] = temp_v19;
          temp_v62 = temp_v19;
          temp_v63 = temp_v19;
          if (((DAT_00476630 & 1) == 0) && (temp_v6 = __cxa_guard_acquire(&DAT_00476630), temp_v6 != 0)) {
            DAT_004efd48 = temp_v14;
            DAT_004efd4c = temp_v36;
            DAT_004efd50 = temp_v36;
            DAT_004efd54 = temp_v36;
            DAT_004efd58 = temp_v14;
            DAT_004efd5c = temp_v36;
            DAT_004efd60 = temp_v36;
            DAT_004efd64 = temp_v36;
            DAT_004efd68 = temp_v14;
          }
          nn_math_ARMv6_MTX33CopyAsm(&temp_v64,&DAT_004efd48);
          temp_v6 = ((int)g_lmapMainState) + temp_v5 * 0x88;
          temp_v64 = *(float *)(temp_v6 + 0xab8);
          temp_v65 = *(float *)(temp_v6 + 0xabc);
          temp_v66 = *(float *)(temp_v6 + 0xac0);
          temp_v67 = *(float *)(temp_v6 + 0xac4);
          temp_v68 = *(unsigned int *)(temp_v6 + 0xac8);
          temp_v71 = *(unsigned int *)(temp_v6 + 0xad8);
          temp_v70 = *(unsigned int *)(temp_v6 + 0xad4);
          uStack_110 = *(unsigned int *)(temp_v6 + 0xacc);
          temp_v69 = *(float *)(temp_v6 + 0xad0);
          temp_v61[0xc] = temp_v36 + *(float *)(temp_v6 + 0xaac) * temp_v14;
          temp_v62 = temp_v36 + *(float *)(temp_v6 + 0xab0) * temp_v14;
          temp_v63 = temp_v36 + *(float *)(temp_v6 + 0xab4) * temp_v14;
          temp_v74 = (float)temp_v29;
          temp_v72 = *(float *)(temp_v6 + 0xadc) * temp_v14 * temp_v74;
          temp_v73 = *(float *)(temp_v6 + 0xae0) * temp_v14 * temp_v74;
          temp_v74 = *(float *)(temp_v6 + 0xae4) * temp_v14 * temp_v74;
          temp_v80 = temp_v71;
          orientedBoundsUpdateAxes(temp_v61 + 0xc);
          temp_v36 = temp_v73;
          if (temp_v73 < temp_v72) {
            temp_v36 = temp_v72;
          }
          temp_v16 = temp_v74;
          if (temp_v74 < temp_v36) {
            temp_v16 = temp_v36;
          }
          temp_v16 = temp_v16 * (float)temp_v37;
          if ((((temp_v16 >= ((float)temp_v22 * temp_v61[0xc] +
                            (float)((unsigned long long)temp_v18 >> 0x20) * temp_v62 +
                           (float)temp_v18 * temp_v63) - (float)((unsigned long long)temp_v22 >> 0x20)) &&
               (temp_v16 >= ((float)((unsigned long long)temp_v29 >> 0x20) * temp_v61[0xc] +
                           (float)((unsigned long long)temp_v26 >> 0x20) * temp_v62 +
                          (float)temp_v26 * temp_v63) - temp_v23)) &&
              (temp_v16 >= ((float)((unsigned long long)temp_v40 >> 0x20) * temp_v61[0xc] +
                          (float)temp_v40 * temp_v62 + (float)((unsigned long long)temp_v37 >> 0x20) * temp_v63
                         ) - temp_v78)) &&
             (temp_v16 >= (temp_v75 * temp_v61[0xc] + temp_v8 * temp_v13 * temp_v62 +
                        temp_v76 * temp_v63) - temp_v79)) {
            lmapSlotSetVisible(temp_v5,1);
          }
          else {
            lmapSlotSetVisible(temp_v5,0);
          }
          temp_v5 = temp_v5 + 1;
        } while (temp_v5 < *(int *)(*(int *)(temp_v77 + 0xa9c) + 4));
      }
    }
  }
  return;
}

} /* extern "C" */
