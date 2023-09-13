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
	bool
	Одинаковая
	(
		readonly generic * readonly Память_0,
		readonly generic * readonly Память_1,
		readonly uint Длина
	)
	{
		if (Память_0 == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Память_0 == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Память_1 == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Память_1 == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если две области памяти имеет нулевую длину,
		// считаем, что они одинаковые

		if (Длина == 0)
		{
			return
			true;
		}




		readonly
		int
		Результат =
		Фреймворк::memcmp
		(
			Память_0,		// const void *buffer1
			Память_1,		// const void *buffer2
			Длина			// size_t count
		);




		if (Результат == 0)
		{
			return
			true;
		}
		else
		{
			return
			false;
		}
	}
}
