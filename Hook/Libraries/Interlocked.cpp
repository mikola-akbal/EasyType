namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"




namespace
Interlocked
{
	// LONG
	// 
	// A 32-bit signed integer. The range is -2147483648 through 2147483647 decimal.
	// 
	// This type is declared in WinNT.h as follows:
	// 
	// typedef long LONG;




	// A LONG64 is a 64-bit signed integer.
	// 
	// This type is declared as follows :
	// 
	// typedef signed __int64 LONG64, * PLONG64;




	// Двоичная арифметика выполняется одинаково:
	// 
	// 1) и для знаковых значений со старшим битом, обозначающим знак;
	// 2) и для беззнаковых значений со старшим битом в обычной роли значащего бита.
	// 
	// В ассемблере есть только одна инструкция - и для сложения и для вычитания.




	int16
	Инкремент(int16 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedIncrement16
		(
			(Фреймворк::SHORT volatile *)Переменная		// [in, out] SHORT volatile * Addend
		);




		return
		Результат;
	}




	uint16
	Инкремент(uint16 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedIncrement16
		(
			(Фреймворк::SHORT volatile *)Переменная		// [in, out] SHORT volatile * Addend
		);




		return
		(uint16)Результат;
	}




	int32
	Инкремент(int32 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedIncrement
		(
			(Фреймворк::LONG volatile *)Переменная		// [in, out] LONG volatile * Addend
		);




		return
		Результат;
	}




	uint32
	Инкремент(uint32 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedIncrement
		(
			(Фреймворк::LONG volatile *)Переменная		// [in, out] LONG volatile * Addend
		);




		return
		(uint32)Результат;
	}




	int64
	Инкремент(int64 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)1							// [in]      LONG64            Value
		);




		return
		Результат;
	}




	uint64
	Инкремент(uint64 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)1							// [in]      LONG64            Value
		);




		return
		(uint64)Результат;
	}




	int16
	Декремент(int16 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedDecrement16
		(
			(Фреймворк::SHORT volatile *)Переменная		// [in, out] SHORT volatile * Addend
		);




		return
		Результат;
	}




	uint16
	Декремент(uint16 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedDecrement16
		(
			(Фреймворк::SHORT volatile *)Переменная		// [in, out] SHORT volatile * Addend
		);




		return
		(uint16)Результат;
	}




	int32
	Декремент(int32 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedDecrement
		(
			(Фреймворк::LONG volatile *)Переменная		// [in, out] LONG volatile * Addend
		);




		return
		Результат;
	}




	uint32
	Декремент(uint32 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedDecrement
		(
			(Фреймворк::LONG volatile *)Переменная		// [in, out] LONG volatile * Addend
		);




		return
		(uint32)Результат;
	}




	int64
	Декремент(int64 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)(-1)							// [in]      LONG64            Value
		);




		return
		Результат;
	}




	uint64
	Декремент(uint64 volatile * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)(-1)							// [in]      LONG64            Value
		);




		return
		(uint64)Результат;
	}




	int32
	Добавить
	(
		int32 volatile * readonly Переменная,
		readonly int32 Добавить
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG volatile *)Переменная,		// [in, out] LONG volatile * Addend
			(Фреймворк::LONG)Добавить					// [in]      LONG            Value
		);




		return
		Результат;
	}




	uint32
	Добавить
	(
		uint32 volatile * readonly Переменная,
		readonly uint32 Добавить
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG volatile *)Переменная,		// [in, out] LONG volatile * Addend
			(Фреймворк::LONG)Добавить					// [in]      LONG            Value
		);




		return
		(uint32)Результат;
	}




	int64
	Добавить
	(
		int64 volatile * readonly Переменная,
		readonly int64 Добавить
	)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)Добавить						// [in]      LONG64            Value
		);




		return
		Результат;
	}




	uint64
	Добавить
	(
		uint64 volatile * readonly Переменная,
		readonly uint64 Добавить
	)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Addend
			(Фреймворк::LONG64)Добавить						// [in]      LONG64            Value
		);




		return
		(uint64)Результат;
	}




	int8
	Обмен
	(
		int8 volatile * readonly Переменная,
		readonly int8 Обмен
	)
	{
		readonly
		Фреймворк::CHAR
		Результат =
		Фреймворк::_InterlockedExchange8
		(
			(Фреймворк::CHAR volatile *)Переменная,		// [in, out] CHAR volatile * Target
			(Фреймворк::CHAR)Обмен						// [in]      CHAR            Value
		);




		return
		Результат;
	}




	uint8
	Обмен
	(
		uint8 volatile * readonly Переменная,
		readonly uint8 Обмен
	)
	{
		readonly
		Фреймворк::CHAR
		Результат =
		Фреймворк::_InterlockedExchange8
		(
			(Фреймворк::CHAR volatile *)Переменная,		// [in, out] CHAR volatile * Target
			(Фреймворк::CHAR)Обмен						// [in]      CHAR            Value
		);




		return
		Результат;
	}




	int16
	Обмен
	(
		int16 volatile * readonly Переменная,
		readonly int16 Обмен
	)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedExchange16
		(
			(Фреймворк::SHORT volatile *)Переменная,	// [in, out] SHORT volatile * Destination
			(Фреймворк::SHORT)Обмен						// [in]      SHORT            ExChange
		);




		return
		Результат;
	}




	uint16
	Обмен
	(
		uint16 volatile * readonly Переменная,
		readonly uint16 Обмен
	)
	{
		readonly
		Фреймворк::SHORT
		Результат =
		Фреймворк::_InterlockedExchange16
		(
			(Фреймворк::SHORT volatile *)Переменная,	// [in, out] SHORT volatile * Destination
			(Фреймворк::SHORT)Обмен						// [in]      SHORT            ExChange
		);




		return
		Результат;
	}




	int32
	Обмен
	(
		int32 volatile * readonly Переменная,
		readonly int32 Обмен
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedExchange
		(
			(Фреймворк::LONG volatile *)Переменная,		// [in, out] LONG volatile * Target
			(Фреймворк::LONG)Обмен						// [in]      LONG            Value
		);




		return
		Результат;
	}




	uint32
	Обмен
	(
		uint32 volatile * readonly Переменная,
		readonly uint32 Обмен
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InterlockedExchange
		(
			(Фреймворк::LONG volatile *)Переменная,		// [in, out] LONG volatile * Target
			(Фреймворк::LONG)Обмен						// [in]      LONG            Value
		);




		return
		Результат;
	}




	#if defined(_M_AMD64)

		int64
		Обмен
		(
			int64 volatile * readonly Переменная,
			readonly int64 Обмен
		)
		{
			readonly
			Фреймворк::LONG64
			Результат =
			Фреймворк::_InterlockedExchange64
			(
				(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Target
				(Фреймворк::LONG64)Обмен						// [in]      LONG64            Value
			);




			return
			Результат;
		}




		uint64
		Обмен
		(
			uint64 volatile * readonly Переменная,
			readonly uint64 Обмен
		)
		{
			readonly
			Фреймворк::LONG64
			Результат =
			Фреймворк::_InterlockedExchange64
			(
				(Фреймворк::LONG64 volatile *)Переменная,		// [in, out] LONG64 volatile * Target
				(Фреймворк::LONG64)Обмен						// [in]      LONG64            Value
			);




			return
			Результат;
		}

	#endif

}
