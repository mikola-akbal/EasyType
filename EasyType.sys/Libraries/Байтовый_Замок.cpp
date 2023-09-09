#include <errhandlingapi.h>




#include "Generic.h"
#include "Замок.h"




namespace
Замок
{
	/// <summary>
	/// Значение свободного Байтового Замка
	/// </summary>
	readonly
	byte
	Свободен =
	0;




	/// <summary>
	/// Значение занятого Байтового Замка
	/// </summary>
	readonly
	byte
	Занят =
	1;




	#if defined(_M_AMD64)

		/* Реализация в отдельном ассемблерном модуле */

		extern "C"
		proc
		Byte_Locker_Lock(byte * readonly Замок);

	#elif defined(_M_IX86)

		extern "C"
		__declspec(naked)
		proc
		Byte_Locker_Lock(byte * readonly Замок)
		{
			__asm
			{
				// al = значение занятого Байтового Замка
				mov al, 1

				// ecx = адрес Байтового Замка
				mov ecx, dword ptr[esp + 4]

			Exchange_Cycle:

				// Атомарный обмен : byte <=> al
				// (сигнал LOCK# генерируется для этой инструкции автоматически)
				xchg byte ptr[ecx], al

				// Если замок всё ещё занят другим потоком - повторить
				test al, al
				jnz Exchange_Cycle

				// Готово - замок занят этим потоком

				ret
			}
		}

	#endif




	proc
	Занять(byte * readonly Замок)
	{
		if (KeGetCurrentIrql() != PASSIVE_LEVEL)
		if (Замок == null)
		{
			RaiseException
			(
				0,			// [in] DWORD           dwExceptionCode
				0,			// [in] DWORD           dwExceptionFlags
				0,			// [in] DWORD           nNumberOfArguments
				null		// [in] const ULONG_PTR * lpArguments
			);
		}




		Byte_Locker_Lock(Замок);
	}




	proc
	Освободить(byte * readonly Замок)
	{
		*Замок = Замок::Свободен;
	}
}
