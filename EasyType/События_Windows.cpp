#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"

#include "Раскладка_Потока.h"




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
		HWINEVENTHOOK
		System_Foreground = null;




		/// <summary>
		/// Описатель обработчика EVENT_OBJECT_FOCUS
		/// </summary>
		static
		HWINEVENTHOOK
		Object_Focus = null;




		/// <summary>
		/// Описатель обработчика EVENT_SYSTEM_MINIMIZEEND
		/// </summary>
		static
		HWINEVENTHOOK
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
		HWINEVENTHOOK hWinEventHook,
		DWORD event,
		HWND hwnd,
		LONG idObject,
		LONG idChild,
		DWORD idEventThread,
		DWORD dwmsEventTime
	)
	{
		DWORD Id_Потока = GetWindowThreadProcessId
		(
			hwnd,	// [in] HWND hWnd
			null	// [out, optional] LPDWORD lpdwProcessId
		);




		Раскладка_Потока::Обновить_Состояние_EasyType(Id_Потока);
	}




	bool Прослушивать()
	{
		Описатели::System_Foreground = SetWinEventHook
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
			error_last();

			error(L"События_Windows::Прослушивать() - error in SetWinEventHook(EVENT_SYSTEM_FOREGROUND)");

			return false;
		}




		Описатели::Object_Focus = SetWinEventHook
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
			error_last();

			error(L"События_Windows::Прослушивать() - error in SetWinEventHook(EVENT_OBJECT_FOCUS)");

			return false;
		}




		Описатели::System_Minimize_End = SetWinEventHook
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
			error_last();

			error(L"События_Windows::Прослушивать() - error in SetWinEventHook(EVENT_SYSTEM_MINIMIZEEND)");

			return false;
		}




		return true;
	}




	proc Остановить_Прослушивание()
	{
		if (Описатели::System_Foreground != null)
		{
			if (!UnhookWinEvent(Описатели::System_Foreground))
			{
				error_last();

				error(L"События_Windows::Остановить_Прослушивание() - error in UnhookWinEvent(System_Foreground)");
			}




			Описатели::System_Foreground = null;
		}




		if (Описатели::Object_Focus != null)
		{
			if (!UnhookWinEvent(Описатели::Object_Focus))
			{
				error_last();

				error(L"События_Windows::Остановить_Прослушивание() - error in UnhookWinEvent(Object_Focus)");
			}




			Описатели::Object_Focus = null;
		}




		if (Описатели::System_Minimize_End != null)
		{
			if (!UnhookWinEvent(Описатели::System_Minimize_End))
			{
				error_last();

				error(L"События_Windows::Остановить_Прослушивание() - error in UnhookWinEvent(System_Minimize_End)");
			}




			Описатели::System_Minimize_End = null;
		}
	}
}
