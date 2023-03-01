#pragma once

#include "units\generic.h"

proc Клавиатура_Инициализировать();

typedef struct {
	HKL English_US;
	HKL Russian_RU;
	HKL Ukrainian_UA;
} Раскладки_Клавиатур_;

extern Раскладки_Клавиатур_ Раскладки_Клавиатур;
