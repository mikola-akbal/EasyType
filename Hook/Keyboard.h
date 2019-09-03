#pragma once

#include "..\common\generic.h"

proc KeyboardInitialize();

typedef struct {
	HKL EnglishUS;
	HKL RussianRU;
	HKL UkrainianUA;
} KeyboardLayouts_;

extern KeyboardLayouts_ KeyboardLayouts;
