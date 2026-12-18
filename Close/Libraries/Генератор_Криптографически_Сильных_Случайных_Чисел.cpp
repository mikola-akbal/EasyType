namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Bcrypt_H

		#define Bcrypt_H

		#include <bcrypt.h>

		#pragma comment(lib, "Bcrypt.lib")

	#endif
}




#include "Generic.h"
#include "Генератор_Криптографически_Сильных_Случайных_Чисел.h"




/// <summary>
/// То же, что STATUS_SUCCESS
/// </summary>
/// 
/// <remarks>
/// ntstatus.h:
/// 
/// #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
/// </remarks>
#define STATUS_SUCCESS_ (0)




namespace
Генератор_Криптографически_Сильных_Случайных_Чисел
{
	proc
	Получить_Байты
	(
		byte * readonly Буфер,
		readonly uint32 Длина
	)
	{
		readonly
		Фреймворк::NTSTATUS
		Результат =
		Фреймворк::BCryptGenRandom
		(
			null,								// [in, out] BCRYPT_ALG_HANDLE hAlgorithm
			Буфер,								// [in, out] PUCHAR            pbBuffer
			Длина,								// [in]      ULONG             cbBuffer
			BCRYPT_USE_SYSTEM_PREFERRED_RNG		// [in]      ULONG             dwFlags
		);




		if (Результат != STATUS_SUCCESS_)
		{
			Генератор_Криптографически_Сильных_Случайных_Чисел::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в BCryptGenRandom()";

			Исключение.Код_Ошибки = Результат;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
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
			length(Uint64)			// readonly uint32 Длина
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
			length(Int64)			// readonly uint32 Длина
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
			length(Uint32)			// readonly uint32 Длина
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
			length(Int32)			// readonly uint32 Длина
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
			length(Uint16)			// readonly uint32 Длина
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
			length(Int16)			// readonly uint32 Длина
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
			length(Uint8)			// readonly uint32 Длина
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
			length(Int8)			// readonly uint32 Длина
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
			length(Uint)			// readonly uint32 Длина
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
			length(Sint)			// readonly uint32 Длина
		);




		return
		Sint;
	}
}
