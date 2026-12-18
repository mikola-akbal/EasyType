namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Emmintrin_H

		#define Emmintrin_H

		#include <emmintrin.h>

	#endif
}




#include "Generic.h"
#include "Замок.h"




namespace
Замок
{
	/// <summary>
	/// Значение свободного Замка
	/// </summary>
	readonly
	byte
	Свободен =
	0;




	/// <summary>
	/// Значение занятого Замка
	/// </summary>
	readonly
	byte
	Занят =
	1;




	#if defined(_M_AMD64)

		/* Реализация в отдельном ассемблерном модуле */

		extern "C"
		proc
		Locker_Lock(byte volatile * readonly Замок);

	#elif defined(_M_IX86)

		extern "C"
		proc
		Locker_Lock(byte volatile * readonly Замок)
		{
			// Цикл занятия

			while (true)
			{
				readonly
				byte
				Предыдущее_Значение =
				(byte)
				Фреймворк::_InterlockedExchange8
				(
					(Фреймворк::CHAR volatile *)Замок,		// [in, out] CHAR volatile * Target
					(Фреймворк::CHAR)Занят					// [in]      CHAR            Value
				);




				// Если предыдущее значение равно Свободен,
				// Замок оказался занят этим потоком в результате последней операции обмена

				if (Предыдущее_Значение == Свободен)
				{
					return;
				}




				// Инструкция PAUSE, облегчающая жадный цикл спин-лока

				Фреймворк::_mm_pause();
			}
		}

	#endif




	proc
	Занять(byte volatile * readonly Замок)
	{
		if (Замок == null)
		{
			Замок::Исключение Исключение;

			Исключение.Сообщение = L"Замок == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Locker_Lock(Замок);
	}




	proc
	Освободить(byte volatile * readonly Замок)
	{
		if (Замок == null)
		{
			Замок::Исключение Исключение;

			Исключение.Сообщение = L"Замок == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		*Замок =
		Замок::Свободен;
	}
}
