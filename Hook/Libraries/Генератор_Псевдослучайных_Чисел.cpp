namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Stdlib_H

		#define Stdlib_H

		// rand_s depends on the RtlGenRandom API, which is only available in Windows XP and later
		#define _CRT_RAND_S

		#include <stdlib.h>

	#endif
}




#include "Generic.h"
#include "Генератор_Псевдослучайных_Чисел.h"
#include "Время.h"




namespace
Генератор_Псевдослучайных_Чисел
{
	static
	proc
	Установить_Случайную_Начальную_Точку()
	{
		readonly
		uint64
		Количество_100_Наносекундных_Интервалов_С_1_Января_1601 =
		Время::Текущее::UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601();




		readonly
		uint32
		Случайная_Начальная_Точка =
		(uint32)Количество_100_Наносекундных_Интервалов_С_1_Января_1601;




		Фреймворк::srand
		(
			Случайная_Начальная_Точка		// unsigned int seed
		);
	}




	static
	uint32
	Получить_Псевдослучайный_Uint32()
	{
		uint32
		Псевдослучайный_Uint32;




		readonly
		Фреймворк::errno_t
		Результат =
		Фреймворк::rand_s
		(
			&Псевдослучайный_Uint32		// unsigned int * randomValue
		);




		// Return Value:
		// 
		// Zero if successful, otherwise, an error code

		if (Результат == 0)
		{
			return
			Псевдослучайный_Uint32;
		}
		else
		{
			Генератор_Псевдослучайных_Чисел::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в rand_s()";

			Исключение.Errno = Результат;

			Исключение.Параметры_Указатели[0] = &Псевдослучайный_Uint32;

			Исключение.Параметры_Uint64[0] = Псевдослучайный_Uint32;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Получить_Байты
	(
		byte * readonly Буфер,
		readonly uint Длина
	)
	{
		Установить_Случайную_Начальную_Точку();




		readonly
		uint
		Количество_Целых_Uint32 =
		Длина / length(uint32);




		readonly
		uint
		Количество_Байт_В_Остатке =
		Длина % length(uint32);




		for (uint Индекс = 0; Индекс < Количество_Целых_Uint32; Индекс++)
		{
			readonly
			uint32
			Псевдослучайный_Uint32 =
			Получить_Псевдослучайный_Uint32();




			*((uint32 *)Буфер + Индекс) =
			Псевдослучайный_Uint32;
		}




		if (Количество_Байт_В_Остатке > 0)
		{
			uint32
			Псевдослучайный_Uint32 =
			Получить_Псевдослучайный_Uint32();




			for (uint Индекс = 0; Индекс < Количество_Байт_В_Остатке; Индекс++)
			{
				readonly
				byte
				Псевдослучайный_Байт =
				(byte)Псевдослучайный_Uint32;




				*(Буфер + Количество_Целых_Uint32 * length(uint32) + Индекс) = Псевдослучайный_Байт;




				Псевдослучайный_Uint32 >>= 8;
			}
		}
	}




	uint64
	Получить_Uint64()
	{
		uint64
		Uint64;




		Получить_Байты
		(
			(byte *)&Uint64,		// byte * readonly Буфер
			length(Uint64)			// readonly uint Длина
		);




		return
		Uint64;
	}




	int64
	Получить_Int64()
	{
		int64
		Int64;




		Получить_Байты
		(
			(byte *)&Int64,			// byte * readonly Буфер
			length(Int64)			// readonly uint Длина
		);




		return
		Int64;
	}




	uint32
	Получить_Uint32()
	{
		uint32
		Uint32;




		Получить_Байты
		(
			(byte *)&Uint32,		// byte * readonly Буфер
			length(Uint32)			// readonly uint Длина
		);




		return
		Uint32;
	}




	int32
	Получить_Int32()
	{
		int32
		Int32;




		Получить_Байты
		(
			(byte *)&Int32,			// byte * readonly Буфер
			length(Int32)			// readonly uint Длина
		);




		return
		Int32;
	}




	uint16
	Получить_Uint16()
	{
		uint16
		Uint16;




		Получить_Байты
		(
			(byte *)&Uint16,		// byte * readonly Буфер
			length(Uint16)			// readonly uint Длина
		);




		return
		Uint16;
	}




	int16
	Получить_Int16()
	{
		int16
		Int16;




		Получить_Байты
		(
			(byte *)&Int16,			// byte * readonly Буфер
			length(Int16)			// readonly uint Длина
		);




		return
		Int16;
	}




	uint8
	Получить_Uint8()
	{
		uint8
		Uint8;




		Получить_Байты
		(
			(byte *)&Uint8,			// byte * readonly Буфер
			length(Uint8)			// readonly uint Длина
		);




		return
		Uint8;
	}




	int8
	Получить_Int8()
	{
		int8
		Int8;




		Получить_Байты
		(
			(byte *)&Int8,			// byte * readonly Буфер
			length(Int8)			// readonly uint Длина
		);




		return
		Int8;
	}




	uint
	Получить_Uint()
	{
		uint
		Uint;




		Получить_Байты
		(
			(byte *)&Uint,			// byte * readonly Буфер
			length(Uint)			// readonly uint Длина
		);




		return
		Uint;
	}




	sint
	Получить_Sint()
	{
		sint
		Sint;




		Получить_Байты
		(
			(byte *)&Sint,			// byte * readonly Буфер
			length(Sint)			// readonly uint Длина
		);




		return
		Sint;
	}
}
