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
#include "Флаг.h"




namespace
Флаг
{
	Флаг::Описатель
	Создать()
	{
		readonly
		Фреймворк::HANDLE
		Описатель =
		Фреймворк::CreateEventW
		(
			NULL,		// [in, optional] LPSECURITY_ATTRIBUTES lpEventAttributes
			TRUE,		// [in]           BOOL                  bManualReset
			FALSE,		// [in]           BOOL                  bInitialState
			NULL		// [in, optional] LPCWSTR               lpName
		);




		if (Описатель == null)
		{
			Флаг::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateEventW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Описатель;
	}




	proc
	Закрыть(readonly Флаг::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::CloseHandle(Описатель);




		if (!Результат)
		{
			Флаг::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CloseHandle(Описатель Флага)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Установить(readonly Флаг::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetEvent(Описатель);




		if (!Результат)
		{
			Флаг::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetEvent()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Сбросить(readonly Флаг::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::ResetEvent(Описатель);




		if (!Результат)
		{
			Флаг::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ResetEvent()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Пульс(readonly Флаг::Описатель Описатель)
	{
		Установить(Описатель);

		Сбросить(Описатель);
	}




	/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
		WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
		WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
	*/
	#define WAIT_OBJECT_0_ (0)




	bool
	Ожидание_Установки
	(
		readonly Флаг::Описатель Описатель,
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




		Флаг::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в WaitForSingleObject(Описатель Флага)";

		Исключение.GetLastError = Фреймворк::GetLastError();

		Исключение.Параметры_Uint64[0] = Результат;

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	Ожидание_Установки(readonly Флаг::Описатель Описатель)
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
			Флаг::Исключение Исключение;

			Исключение.Сообщение = L"Флаг::Ожидание_Установки(Описатель Флага, Бесконечность) вернула false - так быть не должно";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
