namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"
#include "Units\Журнал.h"

#include "Состояние_EasyType.h"




namespace События_Windows
{
	/// <summary>
	/// Описатели обработчиков
	/// </summary>
	namespace Описатели
	{
		/// <summary>
		/// Описатель обработчика EVENT_SYSTEM_FOREGROUND
		/// </summary>
		static
		Framework::HWINEVENTHOOK
		System_Foreground = null;




		/// <summary>
		/// Описатель обработчика EVENT_OBJECT_FOCUS
		/// </summary>
		static
		Framework::HWINEVENTHOOK
		Object_Focus = null;




		/// <summary>
		/// Описатель обработчика EVENT_SYSTEM_MINIMIZEEND
		/// </summary>
		static
		Framework::HWINEVENTHOOK
		System_Minimize_End = null;
	}




	/// <summary>
	/// Обработчик событий Windows
	/// </summary>
	static
	proc
	__stdcall
	Обработчик
	(
		Framework::HWINEVENTHOOK HWINEVENTHOOK,
		Framework::DWORD event,
		Framework::HWND hWnd,
		Framework::LONG idObject,
		Framework::LONG idChild,
		Framework::DWORD idEventThread,
		Framework::DWORD dwmsEventTime
	)
	{
		try
		{
			readonly
			Framework::DWORD
			Id_Потока =
			Framework::GetWindowThreadProcessId
			(
				hWnd,	// [in]            HWND    hWnd
				null	// [out, optional] LPDWORD lpdwProcessId
			);

			if (Id_Потока == 0)
			{
				readonly
				Framework::DWORD
				Последняя_Ошибка =
				Framework::GetLastError();

				// Время от времени возникает следующая ошибка:
				// 
				// Invalid window handle.
				// 
				// Вероятно, к моменту вызова обработчика окно уже разрушено.

				if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
				{
					return;
				}




				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetWindowThreadProcessId()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = hWnd;

				Исключение.Параметры_Uint64[0] = event;

				Исключение.Параметры_Uint64[1] = idObject;

				Исключение.Параметры_Uint64[2] = idChild;

				Исключение.Параметры_Uint64[3] = idEventThread;

				Исключение.Параметры_Uint64[4] = dwmsEventTime;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Состояние_EasyType::Обновить
			(
				Id_Потока,		// readonly uint32 Id_Потока_Ввода
				0,				// readonly uint32 Раскладка_Клавиатуры
				0				// readonly uint8 Битность
			);
		}
		catch (readonly Исключение & Исключение)
		{
			Журнал::Запись_Исключение(&Исключение);

			// Съедаем исключение чтобы не мешать другим обработчикам
		}
		catch (...)
		{
			Журнал::Запись(L"Исключение ...");

			Журнал::Запись(L"Файл = ", __FILEW__);

			Журнал::Запись(L"Номер строки = ", __LINE__);

			// Съедаем исключение чтобы не мешать другим обработчикам
		}
	}




	proc
	Прослушивать()
	{
		Описатели::System_Foreground =
		Framework::SetWinEventHook
		(
			EVENT_SYSTEM_FOREGROUND,	// eventMin
			EVENT_SYSTEM_FOREGROUND,	// eventMax
			NULL,						// hmodWinEventProc
			Обработчик,					// pfnWinEventProc
			0,							// idProcess - 0 - events from all processes on the current desktop
			0,							// idThread - 0 - associated with all existing threads on the current desktop
			WINEVENT_OUTOFCONTEXT		// dwFlags
		);

		if (Описатели::System_Foreground == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_SYSTEM_FOREGROUND)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Обработчик;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Описатели::Object_Focus =
		Framework::SetWinEventHook
		(
			EVENT_OBJECT_FOCUS,		// eventMin
			EVENT_OBJECT_FOCUS,		// eventMax
			NULL,					// hmodWinEventProc
			Обработчик,				// pfnWinEventProc
			0,						// idProcess - 0 - events from all processes on the current desktop
			0,						// idThread - 0 - associated with all existing threads on the current desktop
			WINEVENT_OUTOFCONTEXT	// dwFlags
		);

		if (Описатели::Object_Focus == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_OBJECT_FOCUS)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Обработчик;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Описатели::System_Minimize_End =
		Framework::SetWinEventHook
		(
			EVENT_SYSTEM_MINIMIZEEND,	// eventMin
			EVENT_SYSTEM_MINIMIZEEND,	// eventMax
			NULL,						// hmodWinEventProc
			Обработчик,					// pfnWinEventProc
			0,							// idProcess - 0 - events from all processes on the current desktop
			0,							// idThread - 0 - associated with all existing threads on the current desktop
			WINEVENT_OUTOFCONTEXT		// dwFlags
		);

		if (Описатели::System_Minimize_End == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_SYSTEM_MINIMIZEEND)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Обработчик;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Остановить_Прослушивание()
	{
		if (Описатели::System_Foreground != null)
		{
			readonly
			Framework::BOOL
			Результат =
			Framework::UnhookWinEvent(Описатели::System_Foreground);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(System_Foreground)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::System_Foreground = null;
		}




		if (Описатели::Object_Focus != null)
		{
			readonly
			Framework::BOOL
			Результат =
			Framework::UnhookWinEvent(Описатели::Object_Focus);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(Object_Focus)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::Object_Focus = null;
		}




		if (Описатели::System_Minimize_End != null)
		{
			readonly
			Framework::BOOL
			Результат =
			Framework::UnhookWinEvent(Описатели::System_Minimize_End);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(System_Minimize_End)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::System_Minimize_End = null;
		}
	}
}
