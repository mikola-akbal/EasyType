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
	Описатель_Семафора
	Создать()
	{
		readonly
		Фреймворк::HANDLE
		Семафор =
		Фреймворк::CreateSemaphoreW
		(
			null,		// [in, optional] LPSECURITY_ATTRIBUTES lpSemaphoreAttributes
			1,			// [in]           LONG                  lInitialCount            -    Начальное число свободных "путей" Семафора
			1,			// [in]           LONG                  lMaximumCount            -    Максимальное число "путей" Семафора
			null		// [in, optional] LPCWSTR               lpName
		);




		if (Семафор == null)
		{
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Ошибка в CreateSemaphoreW()";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
		}




		return
		Семафор;
	}




	proc
	Закрыть(readonly Описатель_Семафора Описатель_Семафора)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::CloseHandle(Описатель_Семафора);

		if (!Результат)
		{
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Ошибка в CloseHandle()";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Параметры_Указатели[0] = Описатель_Семафора;

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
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
		readonly Описатель_Семафора Описатель_Семафора,
		readonly uint32 Таймаут_В_Миллисекундах
	)
	{
		readonly
		Фреймворк::DWORD
		Результат =
		Фреймворк::WaitForSingleObject
		(
			Описатель_Семафора,			// [in] HANDLE hHandle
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
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_ABANDONED";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Параметры_Указатели[0] = Описатель_Семафора;

			Исключение_Семафора.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
		}




		if (Результат == WAIT_FAILED_)
		{
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_FAILED";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Параметры_Указатели[0] = Описатель_Семафора;

			Исключение_Семафора.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
		}




		Исключение_Семафора Исключение_Семафора;

		Исключение_Семафора.Сообщение = L"Ошибка в WaitForSingleObject() - неизвестный результат";

		Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

		Исключение_Семафора.Параметры_Указатели[0] = Описатель_Семафора;

		Исключение_Семафора.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

		Исключение_Семафора.Параметры_Uint64[1] = Результат;

		Исключение_Семафора.Файл = __FILEW__;

		Исключение_Семафора.Номер_Строки = __LINE__;

		throw Исключение_Семафора;
	}




	proc
	Занять(readonly Описатель_Семафора Описатель_Семафора)
	{
		readonly
		bool
		Результат =
		Занять
		(
			Описатель_Семафора,
			Бесконечность
		);




		if (Результат == false)
		{
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Занять(Описатель_Семафора, Бесконечность) возвратила false - так быть не должно";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
		}
	}




	proc
	Освободить(readonly Описатель_Семафора Описатель_Семафора)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::ReleaseSemaphore
		(
			Описатель_Семафора,		// [in]            HANDLE hSemaphore
			1,						// [in]            LONG   lReleaseCount
			null					// [out, optional] LPLONG lpPreviousCount
		);




		if (!Результат)
		{
			Исключение_Семафора Исключение_Семафора;

			Исключение_Семафора.Сообщение = L"Ошибка в ReleaseSemaphore()";

			Исключение_Семафора.GetLastError = Фреймворк::GetLastError();

			Исключение_Семафора.Параметры_Указатели[0] = Описатель_Семафора;

			Исключение_Семафора.Файл = __FILEW__;

			Исключение_Семафора.Номер_Строки = __LINE__;

			throw Исключение_Семафора;
		}
	}
}
