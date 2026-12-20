#pragma once




#include "Generic.h"
#include "Файл.h"




namespace
Журнал
{
	proc
	Записать_Строку_Ascii_7
	(
		readonly ::Файл::Описатель Описатель,
		readonly ascii7 * readonly Строка_Ascii_7
	);
}
