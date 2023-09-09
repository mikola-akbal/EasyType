namespace
Фреймворк
{
	#ifndef Ntddk_H

		#define Ntddk_H

		#include <ntddk.h>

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

	#endif




	proc
	Занять(byte volatile * readonly Замок)
	{
		Locker_Lock(Замок);
	}




	proc
	Освободить(byte volatile * readonly Замок)
	{
		*Замок = Замок::Свободен;
	}
}
