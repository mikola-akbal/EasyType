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




#include "Память.h"
#include "Событие.h"




namespace
Событие
{
	Событие::Описатель
	Создать
	(
		readonly Событие::Сброс Сброс,
		readonly bool Начальное_Состояние,
		readonly uni_16_le * readonly Имя
	)
	{
		Фреймворк::BOOL
		Initial_State;

		if (Начальное_Состояние == true)
		{
			Initial_State =
			TRUE;
		}
		else
		{
			Initial_State =
			FALSE;
		}




		readonly
		Фреймворк::HANDLE
		Описатель =
		Фреймворк::CreateEventW
		(
			NULL,						// [in, optional] LPSECURITY_ATTRIBUTES lpEventAttributes
			(Фреймворк::BOOL)Сброс,		// [in]           BOOL                  bManualReset
			Initial_State,				// [in]           BOOL                  bInitialState
			(Фреймворк::LPCWSTR)Имя		// [in, optional] LPCWSTR               lpName
		);




		if (Описатель == null)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateEventW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Описатель;
	}




	Событие::Описатель
	Открыть
	(
		readonly uni_16_le * readonly Имя,
		readonly Событие::Доступ Доступ
	)
	{
		if (Имя == null)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Имя == null - для открытия События требуется имя именованного События";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Фреймворк::HANDLE
		Описатель =
		Фреймворк::OpenEventW
		(
			(Фреймворк::DWORD)Доступ,	// [in] DWORD   dwDesiredAccess
			FALSE,						// [in] BOOL    bInheritHandle
			(Фреймворк::LPCWSTR)Имя		// [in] LPCWSTR lpName
		);




		if (Описатель == null)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в OpenEventW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Описатель;
	}




	proc
	Закрыть(readonly Событие::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::CloseHandle(Описатель);




		if (!Результат)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CloseHandle(Описатель События)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Установить(readonly Событие::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetEvent(Описатель);




		if (!Результат)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetEvent()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Сбросить(readonly Событие::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::ResetEvent(Описатель);




		if (!Результат)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ResetEvent()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	// The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro
	// 
	// WinBase.h:
	// 
	// #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
	// 
	// WinNT.h:
	// 
	// #define STATUS_WAIT_0 ((DWORD)0x00000000L)
	#define WAIT_OBJECT_0_ (0)




	bool
	Ожидание_Установки
	(
		readonly Событие::Описатель Описатель,
		readonly uint32 Миллисекунды
	)
	{
		readonly
		Фреймворк::DWORD
		Результат =
		Фреймворк::WaitForSingleObject
		(
			Описатель,
			Миллисекунды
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




		Событие::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в WaitForSingleObject(Описатель События)";

		Исключение.GetLastError = Фреймворк::GetLastError();

		Исключение.Параметры_Uint64[0] = Результат;

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	Ожидание_Установки(readonly Событие::Описатель Описатель)
	{
		readonly
		bool
		Результат =
		Ожидание_Установки
		(
			Описатель,			// readonly Флаг::Описатель Описатель
			Бесконечность		// readonly uint32 Миллисекунды
		);




		if (Результат == false)
		{
			Событие::Исключение Исключение;

			Исключение.Сообщение = L"Событие::Ожидание_Установки(Описатель События, Бесконечность) вернула false - так быть не должно";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
