#pragma once




#include "Generic.h"
#include "Файл.h"




namespace
Журнал
{
	proc
	Записать_Строку_Uni_16_Le
	(
		readonly Файл::Описатель Описатель,
		readonly uni_16_le * readonly Строка_Uni_16_Le
	);
}
