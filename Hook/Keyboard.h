#pragma once

#include "units\generic.h"

proc Keyboard_Initialize();

typedef struct {
	HKL English_US;
	HKL Russian_RU;
	HKL Ukrainian_UA;
} Keyboard_Layouts_;

extern Keyboard_Layouts_ Keyboard_Layouts;
