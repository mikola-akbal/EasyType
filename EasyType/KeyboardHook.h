#pragma once

#include "..\common\generic.h"

bool KeyboardHookRun();
proc KeyboardHookStop();

// 32 или 64 бита
proc KeyboardHookBitness(uint8 Bitness);
