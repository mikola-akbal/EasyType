namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Generic.h"




namespace Interlocked
{
	/*
		LONG

		A 32-bit signed integer. The range is -2147483648 through 2147483647 decimal.

		This type is declared in WinNT.h as follows:

		typedef long LONG;

	*/




	int32
	Инкремент(int32 * readonly Переменная)
	{
		Framework::LONG Результат = Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			1									// [in]      LONG            Value
		);




		return Результат;
	}




	int32
	Декремент(int32 * readonly Переменная)
	{
		Framework::LONG Результат = Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			(-1)								// [in]      LONG            Value
		);




		return Результат;
	}




	int32
	Добавить(int32 * readonly Переменная, readonly int32 Добавить)
	{
		Framework::LONG Результат = Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend,
			Добавить							// [in] LONG Value
		);




		return Результат;
	}
}
