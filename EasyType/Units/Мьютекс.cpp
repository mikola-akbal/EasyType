namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"
#include "Мьютекс.h"




namespace Мьютекс
{
	Описатель_Мьютекса
	Создать(readonly bool Начальное_Владение)
	{
		readonly
		Framework::HANDLE
		Мьютекс =
		Framework::CreateMutexW
		(
			null,					// [in, optional] LPSECURITY_ATTRIBUTES lpMutexAttributes
			Начальное_Владение,		// [in]           BOOL                  bInitialOwner
			null					// [in, optional] LPCWSTR               lpName
		);

		if (Мьютекс == null)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Ошибка в CreateMutexW()";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Параметры_Uint64[0] = Начальное_Владение;

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
		}




		return Мьютекс;
	}




	proc
	Закрыть(readonly Описатель_Мьютекса Описатель_Мьютекса)
	{
		readonly
		Framework::BOOL
		Результат =
		Framework::CloseHandle(Описатель_Мьютекса);

		if (!Результат)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Ошибка в CloseHandle()";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Параметры_Указатели[0] = Описатель_Мьютекса;

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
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
	Занять(readonly Описатель_Мьютекса Описатель_Мьютекса, readonly uint32 Таймаут_В_Миллисекундах)
	{
		Framework::DWORD Результат = Framework::WaitForSingleObject
		(
			Описатель_Мьютекса,			// [in] HANDLE hHandle
			Таймаут_В_Миллисекундах		// [in] DWORD  dwMilliseconds
		);




		if (Результат == WAIT_OBJECT_0_)
		{
			return true;
		}




		if (Результат == WAIT_TIMEOUT)
		{
			return false;
		}




		if (Результат == WAIT_ABANDONED_)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_ABANDONED";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Параметры_Указатели[0] = Описатель_Мьютекса;

			Исключение_Мьютекса.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
		}




		if (Результат == WAIT_FAILED_)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Ошибка в WaitForSingleObject() - WAIT_FAILED";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Параметры_Указатели[0] = Описатель_Мьютекса;

			Исключение_Мьютекса.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
		}




		Исключение_Мьютекса Исключение_Мьютекса;

		Исключение_Мьютекса.Сообщение = L"Ошибка в WaitForSingleObject() - неизвестный результат";

		Исключение_Мьютекса.GetLastError = Framework::GetLastError();

		Исключение_Мьютекса.Параметры_Указатели[0] = Описатель_Мьютекса;

		Исключение_Мьютекса.Параметры_Uint64[0] = Таймаут_В_Миллисекундах;

		Исключение_Мьютекса.Параметры_Uint64[1] = Результат;

		Исключение_Мьютекса.Файл = __FILEW__;

		Исключение_Мьютекса.Номер_Строки = __LINE__;

		throw Исключение_Мьютекса;
	}




	proc
	Занять(readonly Описатель_Мьютекса Описатель_Мьютекса)
	{
		bool
		Результат =
		Занять(Описатель_Мьютекса, Бесконечность);

		if (Результат == false)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Занять(Описатель_Мьютекса, Бесконечность) возвратила false - так быть не должно";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
		}
	}




	proc
	Освободить(readonly Описатель_Мьютекса Описатель_Мьютекса)
	{
		readonly
		Framework::BOOL
		Результат =
		Framework::ReleaseMutex
		(
			Описатель_Мьютекса		// [in] HANDLE hMutex
		);

		if (!Результат)
		{
			Исключение_Мьютекса Исключение_Мьютекса;

			Исключение_Мьютекса.Сообщение = L"Ошибка в ReleaseMutex()";

			Исключение_Мьютекса.GetLastError = Framework::GetLastError();

			Исключение_Мьютекса.Параметры_Указатели[0] = Описатель_Мьютекса;

			Исключение_Мьютекса.Файл = __FILEW__;

			Исключение_Мьютекса.Номер_Строки = __LINE__;

			throw Исключение_Мьютекса;
		}
	}
}
