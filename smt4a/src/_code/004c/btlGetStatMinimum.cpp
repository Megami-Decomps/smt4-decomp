#include "common.h"
#include "code/Code004c_Smt4a.h"

extern "C" {
/* The minimum of a combatant's stat or counter: -3 for the buff steps (7 to 11). */
s32 btlGetStatMinimum(u32 category)
{
    s32 result = 0;
    switch (category) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        result = -3;
        break;
    }
    return result;
}
}
