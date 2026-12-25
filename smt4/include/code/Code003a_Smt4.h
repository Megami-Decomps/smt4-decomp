#pragma once
#include "common.h"

/* Functions in the 0x003a0000 code block whose subsystem is not known yet; each declaration matches its definition. */
struct Scene;
struct BtlUi;
extern "C" {

/* Adds icons and blinking ones to the row the UI shows: at once, or with an animation. */
void btlUiSetPressTurns(BtlUi *unused, s8 iconChange, s8 blinkingChange);
void btlUiChangePressTurns(BtlUi *unused, s8 iconChange, s8 blinkingChange);

void FUN_003a3914(Scene *scene);

} /* extern "C" */
