namespace
Фреймворк
{
	#ifndef Stdlib_H

		#define Stdlib_H

		#include <stdlib.h>

	#endif
}




#include "Память.h"




#if defined(_M_AMD64)

	/* Реализация в отдельном ассемблерном модуле */

	extern "C"
	byte *
	Memory_Search
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	);

#else

	extern "C"
	byte *
	Memory_Search
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	)
	{
		// Если длина искомого равна 0,
		// считаем, что найдено в начале области поиска

		if (Длина_Искомого == 0)
		{
			return
			(byte *)
			Область_Поиска;
		}




		if (Длина_Области_Поиска < Длина_Искомого)
		{
			return
			null;
		}




		readonly
		byte *
		readonly
		Последний_Указатель =
		Область_Поиска + Длина_Области_Поиска - Длина_Искомого;




		readonly
		uint
		Количество_Сегментов =
		Длина_Искомого / length(uint);




		readonly
		uint
		Остаток =
		Длина_Искомого % length(uint);




		readonly
		byte *
		Текущий_Указатель =
		Область_Поиска;




		for (; Текущий_Указатель <= Последний_Указатель; Текущий_Указатель++)
		{
			bool
			Продолжить =
			false;

			for (uint Индекс = 0; Индекс < Количество_Сегментов; Индекс++)
			{
				if (*((uint *)Текущий_Указатель + Индекс) != *((uint *)Искомое + Индекс))
				{
					Продолжить =
					true;

					break;
				}
			}

			if (Продолжить)
			{
				continue;
			}




			for (uint Индекс = 0; Индекс < Остаток; Индекс++)
			{
				if(*(Текущий_Указатель + Количество_Сегментов * length(uint) + Индекс) != *(Искомое + Количество_Сегментов * length(uint) + Индекс))
				{
					Продолжить =
					true;

					break;
				}
			}

			if (Продолжить)
			{
				continue;
			}




			return
			(byte *)
			Текущий_Указатель;
		}




		return
		null;
	}

#endif




namespace
Память
{
	byte *
	Найти
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	)
	{
		if (Область_Поиска == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Область_Поиска == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Искомое == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Искомое == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Memory_Search
		(
			Область_Поиска,				// readonly byte * readonly Область_Поиска
			Длина_Области_Поиска,		// readonly uint Длина_Области_Поиска
			Искомое,					// readonly byte * readonly Искомое
			Длина_Искомого				// readonly uint Длина_Искомого
		);
	}
}
