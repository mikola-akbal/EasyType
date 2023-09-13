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
#include "Семафор.h"




namespace
Семафор
{
	Семафор::Описатель
	Создать(readonly uni_16_le * readonly Имя)
	{
		readonly
		Фреймворк::HANDLE
		Описатель =
		Фреймворк::CreateSemaphoreW
		(
			NULL,		// [in, optional] LPSECURITY_ATTRIBUTES lpSemaphoreAttributes
			1,			// [in]           LONG                  lInitialCount            -    Начальное число свободных "путей" Семафора
			1,			// [in]           LONG                  lMaximumCount            -    Максимальное число "путей" Семафора
			Имя			// [in, optional] LPCWSTR               lpName
		);




		if (Описатель == null)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateSemaphoreW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Имя;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Описатель;
	}




	Семафор::Описатель
	Создать()
	{
		return
		Создать
		(
			null		// readonly uni_16_le * readonly Имя
		);
	}




	proc
	Закрыть(readonly Семафор::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::CloseHandle(Описатель);




		if (!Результат)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CloseHandle()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
		WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
		WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
	*/
	#define WAIT_OBJECT_0_ (0)




	/*	WinBase.h: #define WAIT_ABANDONED ((STATUS_ABANDONED_WAIT_0 ) + 0 )

		0x00000080
		STATUS_ABANDONED_WAIT_0
	*/
	#define WAIT_ABANDONED_ (0x00000080)




	/*	WinBase.h: #define WAIT_FAILED ((DWORD)0xFFFFFFFF)
	*/
	#define WAIT_FAILED_ (0xFFFFFFFF)




	bool
	Занять
	(
		readonly Семафор::Описатель Описатель,
		readonly uint32 Таймаут_В_Миллисекундах
	)
	{
		readonly
		Фреймворк::DWORD
		Результат =
		Фреймворк::WaitForSingleObject
		(
			Описатель,					// [in] HANDLE hHandle
			Таймаут_В_Миллисекундах		// [in] DWORD  dwMilliseconds
		);




		if (Результат == WAIT_OBJECT_0_)
		{
			return
			true;
		}




		if (Результат == WAIT_TIMEOUT)
		{
			return
			false;
		}




		if (Результат == WAIT_ABANDONED_)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_ABANDONED";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		if (Результат == WAIT_FAILED_)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_FAILED";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Семафор::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в WaitForSingleObject() - неизвестный результат";

		Исключение.GetLastError = Фреймворк::GetLastError();

		Исключение.Параметры_Указатели[0] = Описатель;

		Исключение.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

		Исключение.Параметры_Uint64[1] = Результат;

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	Занять(readonly Семафор::Описатель Описатель)
	{
		readonly
		bool
		Результат =
		Занять
		(
			Описатель,
			Бесконечность
		);




		if (Результат == false)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Занять(Описатель Семафора, Бесконечность) возвратила false - так быть не должно";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Освободить(readonly Семафор::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::ReleaseSemaphore
		(
			Описатель,		// [in]            HANDLE hSemaphore
			1,				// [in]            LONG   lReleaseCount
			null			// [out, optional] LPLONG lpPreviousCount
		);




		if (!Результат)
		{
			Семафор::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ReleaseSemaphore()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
