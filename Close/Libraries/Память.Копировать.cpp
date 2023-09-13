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
	Копировать
	(
		generic * readonly Назначение,
		readonly generic * readonly Источник,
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

		if (Источник == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Источник == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если Длина нулевая - копировать нечего

		if (Длина == 0)
		{
			return;
		}




		Фреймворк::memcpy
		(
			Назначение,		// void * dest
			Источник,		// const void * src
			Длина			// size_t count
		);
	}
}
