namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Поток.h"




namespace Поток
{
	proc
	Сон(readonly uint32 Миллисекунды)
	{
		Framework::Sleep(Миллисекунды);
	}




	proc
	Уступить_Исполнение()
	{
		Framework::SwitchToThread();
	}




	Описатель_Потока
	Создать(readonly Функция_Потока Функция_Потока, generic * readonly Аргумент)
	{
		readonly
		Описатель_Потока
		Описатель =
		Framework::CreateThread
		(
			null,
			0,
			(Framework::LPTHREAD_START_ROUTINE)Функция_Потока,
			Аргумент,
			0,
			null
		);

		if (Описатель == null)
		{
			Исключение_Потока Исключение_Потока;

			Исключение_Потока.Сообщение = L"Ошибка в CreateThread()";

			Исключение_Потока.GetLastError = Framework::GetLastError();

			Исключение_Потока.Файл = __FILEW__;

			Исключение_Потока.Номер_Строки = __LINE__;

			throw Исключение_Потока;
		}




		return Описатель;
	}




	proc
	Освободить(readonly Описатель_Потока Описатель_Потока)
	{
		Framework::BOOL Результат = Framework::CloseHandle(Описатель_Потока);

		if (!Результат)
		{
			Исключение_Потока Исключение_Потока;

			Исключение_Потока.Сообщение = L"Ошибка в CloseHandle()";

			Исключение_Потока.GetLastError = Framework::GetLastError();

			Исключение_Потока.Файл = __FILEW__;

			Исключение_Потока.Номер_Строки = __LINE__;

			throw Исключение_Потока;
		}
	}




	/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
		WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
		WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
	*/
	#define WAIT_OBJECT_0_ (0)




	bool
	Ожидать_Завершение(readonly Описатель_Потока Описатель_Потока, readonly uint32 Миллисекунды)
	{
		Framework::DWORD result = Framework::WaitForSingleObject
		(
			Описатель_Потока,
			Миллисекунды
		);




		if (result == WAIT_OBJECT_0_)
		{
			return true;
		}




		if (result == WAIT_TIMEOUT)
		{
			return false;
		}




		Исключение_Потока Исключение_Потока;

		Исключение_Потока.Сообщение = L"Ошибка в WaitForSingleObject(Поток)";

		Исключение_Потока.GetLastError = Framework::GetLastError();

		Исключение_Потока.Параметры_Указатели[0] = Описатель_Потока;

		Исключение_Потока.Параметры_Uint64[0] = Миллисекунды;

		Исключение_Потока.Файл = __FILEW__;

		Исключение_Потока.Номер_Строки = __LINE__;

		throw Исключение_Потока;
	}




	proc
	Установить_Приоритет(readonly int32 Приоритет)
	{
		Framework::BOOL Результат = Framework::SetThreadPriority
		(
			Framework::GetCurrentThread(),
			Приоритет
		);

		if (!Результат)
		{
			Исключение_Потока Исключение_Потока;

			Исключение_Потока.Сообщение = L"Ошибка в SetThreadPriority()";

			Исключение_Потока.GetLastError = Framework::GetLastError();

			Исключение_Потока.Параметры_Uint64[0] = (uint32)Приоритет;

			Исключение_Потока.Файл = __FILEW__;

			Исключение_Потока.Номер_Строки = __LINE__;

			throw Исключение_Потока;
		}
	}




	uint32
	Id_Текущего()
	{
		return Framework::GetCurrentThreadId();
	}
}
