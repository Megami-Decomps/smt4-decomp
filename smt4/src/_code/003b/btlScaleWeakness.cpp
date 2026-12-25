#include "common.h"

/* Scales the damage of an attack that meets a weakness. */
extern "C" f32 btlScaleWeakness(f32 value)
{
    return value * 1.25f;
}
