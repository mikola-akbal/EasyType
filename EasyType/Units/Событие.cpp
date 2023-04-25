namespace Framework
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




namespace Событие
{
	Описатель_События
	Создать()
	{
		Framework::HANDLE Описатель = Framework::CreateEventW
		(
			null,	/* Default security attributes */
			TRUE,	/* Manual reset */
			FALSE,	/* Initial state - non-signaled */
			null	/* Without name */
		);




		if (Описатель == null)
		{
			Исключение_События Исключение_События;

			Исключение_События.Сообщение = L"Ошибка в CreateEventW()";

			Исключение_События.GetLastError = Framework::GetLastError();

			Исключение_События.Файл = __FILEW__;

			Исключение_События.Номер_Строки = __LINE__;

			throw Исключение_События;
		}




		return Описатель;
	}




	proc
	Закрыть(readonly Описатель_События Описатель_События)
	{
		Framework::BOOL Результат = Framework::CloseHandle(Описатель_События);

		if (!Результат)
		{
			Исключение_События Исключение_События;

			Исключение_События.Сообщение = L"Ошибка в CloseHandle(Описатель_События)";

			Исключение_События.GetLastError = Framework::GetLastError();

			Исключение_События.Файл = __FILEW__;

			Исключение_События.Номер_Строки = __LINE__;

			throw Исключение_События;
		}
	}




	proc
	Установить(readonly Описатель_События Описатель_События)
	{
		Framework::BOOL Результат = Framework::SetEvent(Описатель_События);

		if (!Результат)
		{
			Исключение_События Исключение_События;

			Исключение_События.Сообщение = L"Ошибка в SetEvent()";

			Исключение_События.GetLastError = Framework::GetLastError();

			Исключение_События.Файл = __FILEW__;

			Исключение_События.Номер_Строки = __LINE__;

			throw Исключение_События;
		}
	}




	proc
	Сбросить(readonly Описатель_События Описатель_События)
	{
		Framework::BOOL Результат = Framework::ResetEvent(Описатель_События);

		if (!Результат)
		{
			Исключение_События Исключение_События;

			Исключение_События.Сообщение = L"Ошибка в ResetEvent()";

			Исключение_События.GetLastError = Framework::GetLastError();

			Исключение_События.Файл = __FILEW__;

			Исключение_События.Номер_Строки = __LINE__;

			throw Исключение_События;
		}
	}




	proc
	Пульс(readonly Описатель_События Описатель_События)
	{
		Установить(Описатель_События);

		Сбросить(Описатель_События);
	}




	/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
		WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
		WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
	*/
	#define WAIT_OBJECT_0_ (0)




	bool
	Ожидание_Установки(readonly Описатель_События Описатель_События, readonly uint32 Миллисекунды)
	{
		Framework::DWORD Результат = Framework::WaitForSingleObject
		(
			Описатель_События,
			Миллисекунды
		);




		if (Результат == WAIT_OBJECT_0_)
		{
			return true;
		}




		if (Результат == WAIT_TIMEOUT)
		{
			return false;
		}




		Исключение_События Исключение_События;

		Исключение_События.Сообщение = L"Ошибка в WaitForSingleObject(Описатель_События)";

		Исключение_События.GetLastError = Framework::GetLastError();

		Исключение_События.Параметры_Uint64[0] = Результат;

		Исключение_События.Файл = __FILEW__;

		Исключение_События.Номер_Строки = __LINE__;

		throw Исключение_События;
	}
}
