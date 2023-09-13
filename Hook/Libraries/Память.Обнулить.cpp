namespace
Фреймворк
{
	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif
}




#include "Память.h"




namespace
Память
{
	proc
	Обнулить
	(
		generic * readonly Назначение,
		readonly uint Длина
	)
	{
		if (Назначение == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Назначение == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если Длина нулевая - обнулять нечего

		if (Длина == 0)
		{
			return;
		}




		Фреймворк::memset
		(
			Назначение,		// void * dest
			0,				// int c
			Длина			// size_t count
		);
	}
}
