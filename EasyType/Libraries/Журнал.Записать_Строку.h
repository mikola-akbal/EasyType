#pragma once




#include "Generic.h"
#include "Файл.h"
#include "Журнал.Строка.h"




namespace
Журнал
{
	proc
	Записать_Строку
	(
		readonly ::Файл::Описатель Описатель,
		readonly Журнал::Строка * readonly Строка
	);
}
