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




#include "Поток.h"




namespace
Поток
{
	proc
	Сон(readonly uint32 Миллисекунды)
	{
		Фреймворк::Sleep(Миллисекунды);
	}




	proc
	Уступить_Исполнение()
	{
		Фреймворк::SwitchToThread();
	}




	Поток::Описатель
	Создать
	(
		readonly Поток::Функция Функция,
		generic * readonly Аргумент
	)
	{
		readonly
		Поток::Описатель
		Описатель =
		Фреймворк::CreateThread
		(
			null,
			0,
			(Фреймворк::LPTHREAD_START_ROUTINE)Функция,
			Аргумент,
			0,
			null
		);




		if (Описатель == null)
		{
			Поток::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateThread()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Аргумент;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Описатель;
	}




	proc
	Освободить(readonly Поток::Описатель Описатель)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::CloseHandle(Описатель);

		if (!Результат)
		{
			Поток::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CloseHandle()";

			Исключение.GetLastError = Фреймворк::GetLastError();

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




	bool
	Ожидать_Завершение
	(
		readonly Поток::Описатель Описатель,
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




		Поток::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в WaitForSingleObject(Поток)";

		Исключение.GetLastError = Фреймворк::GetLastError();

		Исключение.Параметры_Указатели[0] = Описатель;

		Исключение.Параметры_Uint64[0] = Миллисекунды;

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	Установить_Приоритет(readonly int32 Приоритет)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetThreadPriority
		(
			Фреймворк::GetCurrentThread(),
			Приоритет
		);




		if (!Результат)
		{
			Поток::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetThreadPriority()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uint64[0] = (uint32)Приоритет;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	uint32
	Id_Текущего()
	{
		return
		Фреймворк::GetCurrentThreadId();
	}
}
