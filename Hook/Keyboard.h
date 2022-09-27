#pragma once

#include "units\generic.h"

proc KeyboardInitialize();

typedef struct {
	HKL EnglishUS;
	HKL RussianRU;
	HKL UkrainianUA;
} KeyboardLayouts_;

extern KeyboardLayouts_ KeyboardLayouts;
