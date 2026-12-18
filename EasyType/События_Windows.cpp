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




#include "Libraries\Generic.h"
#include "Libraries\Журнал.h"




#include "Состояние_EasyType.h"
#include "События_Windows.h"




namespace
События_Windows
{
	/// <summary>
	/// Описатели обработчиков
	/// </summary>
	namespace
	Описатели
	{
		/// <summary>
		/// Описатель обработчика EVENT_SYSTEM_FOREGROUND
		/// </summary>
		static
		Фреймворк::HWINEVENTHOOK
		System_Foreground =
		null;




		/// <summary>
		/// Описатель обработчика EVENT_OBJECT_FOCUS
		/// </summary>
		static
		Фреймворк::HWINEVENTHOOK
		Object_Focus =
		null;




		/// <summary>
		/// Описатель обработчика EVENT_SYSTEM_MINIMIZEEND
		/// </summary>
		static
		Фреймворк::HWINEVENTHOOK
		System_Minimize_End =
		null;
	}




	/// <summary>
	/// Обработчик событий Windows
	/// </summary>
	static
	proc
	__stdcall
	Обработчик
	(
		Фреймворк::HWINEVENTHOOK HWINEVENTHOOK,
		Фреймворк::DWORD event,
		Фреймворк::HWND hWnd,
		Фреймворк::LONG idObject,
		Фреймворк::LONG idChild,
		Фреймворк::DWORD idEventThread,
		Фреймворк::DWORD dwmsEventTime
	)
	{
		try
		{
			readonly
			Фреймворк::DWORD
			Id_Потока =
			Фреймворк::GetWindowThreadProcessId
			(
				hWnd,	// [in]            HWND    hWnd
				null	// [out, optional] LPDWORD lpdwProcessId
			);

			if (Id_Потока == 0)
			{
				readonly
				Фреймворк::DWORD
				Последняя_Ошибка =
				Фреймворк::GetLastError();

				// Время от времени возникает следующая ошибка:
				// 
				// Invalid window handle.
				// 
				// Вероятно, к моменту вызова обработчика окно уже разрушено.

				if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
				{
					return;
				}




				События_Windows::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetWindowThreadProcessId()";

				Исключение.GetLastError = Фреймворк::GetLastError();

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
				Id_Потока		// readonly uint32 Id_Потока_Ввода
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
	Запустить_Прослушивание()
	{
		Описатели::System_Foreground =
		Фреймворк::SetWinEventHook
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
			События_Windows::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_SYSTEM_FOREGROUND)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Обработчик;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Описатели::Object_Focus =
		Фреймворк::SetWinEventHook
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
			События_Windows::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_OBJECT_FOCUS)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Обработчик;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Описатели::System_Minimize_End =
		Фреймворк::SetWinEventHook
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
			События_Windows::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWinEventHook(EVENT_SYSTEM_MINIMIZEEND)";

			Исключение.GetLastError = Фреймворк::GetLastError();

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
			Фреймворк::BOOL
			Результат =
			Фреймворк::UnhookWinEvent(Описатели::System_Foreground);

			if (!Результат)
			{
				События_Windows::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(System_Foreground)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::System_Foreground = null;
		}




		if (Описатели::Object_Focus != null)
		{
			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::UnhookWinEvent(Описатели::Object_Focus);

			if (!Результат)
			{
				События_Windows::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(Object_Focus)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::Object_Focus = null;
		}




		if (Описатели::System_Minimize_End != null)
		{
			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::UnhookWinEvent(Описатели::System_Minimize_End);

			if (!Результат)
			{
				События_Windows::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в UnhookWinEvent(System_Minimize_End)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Описатели::System_Minimize_End = null;
		}
	}
}
