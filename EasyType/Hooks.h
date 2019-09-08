#pragma once

#include "..\common\generic.h"

bool HooksRun();
proc HooksStop();

// 32 или 64 бита
proc HooksBitness(uint8 Bitness);
