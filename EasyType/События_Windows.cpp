#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"

#include "Активация_Раскладки.h"




namespace События_Windows
{
	/// <summary>
	/// Событие EVENT_SYSTEM_FOREGROUND
	/// </summary>
	namespace System_Foreground
	{
		static
		HWINEVENTHOOK
		Описатель = null;




		static
		proc
		__stdcall
		Обработчик(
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

			Активация_Раскладки::Произошла(Id_Потока);
		}
	}




	/// <summary>
	/// Событие EVENT_OBJECT_FOCUS
	/// </summary>
	namespace Object_Focus
	{
		static
		HWINEVENTHOOK
		Описатель = null;




		static
		proc
		__stdcall
		Обработчик(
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

			Активация_Раскладки::Произошла(Id_Потока);
		}
	}




	bool Прослушивать()
	{
		System_Foreground::Описатель = SetWinEventHook
		(
			EVENT_SYSTEM_FOREGROUND,		// eventMin
			EVENT_SYSTEM_FOREGROUND,		// eventMax
			NULL,							// hmodWinEventProc
			System_Foreground::Обработчик,	// pfnWinEventProc
			0,								// idProcess - 0 - events from all processes on the current desktop
			0,								// idThread - 0 - associated with all existing threads on the current desktop
			WINEVENT_OUTOFCONTEXT			// dwFlags
		);

		if (System_Foreground::Описатель == null)
		{
			error_last();

			error("События_Windows::Прослушивать() - error in SetWinEventHook(ForegroundWindowChangeEvent)");

			return false;
		}




		Object_Focus::Описатель = SetWinEventHook
		(
			EVENT_OBJECT_FOCUS,			// eventMin
			EVENT_OBJECT_FOCUS,			// eventMax
			NULL,						// hmodWinEventProc
			Object_Focus::Обработчик,	// pfnWinEventProc
			0,							// idProcess - 0 - events from all processes on the current desktop
			0,							// idThread - 0 - associated with all existing threads on the current desktop
			WINEVENT_OUTOFCONTEXT		// dwFlags
		);

		if (Object_Focus::Описатель == null)
		{
			error_last();

			error("События_Windows::Прослушивать() - error in SetWinEventHook(ObjectFocusEvent)");

			return false;
		}




		return true;
	}




	proc Остановить_Прослушивание()
	{
		if (System_Foreground::Описатель != null)
		{
			if (!UnhookWinEvent(System_Foreground::Описатель))
			{
				error_last();

				error("События_Windows::Остановить_Прослушивание() - error in UnhookWinEvent(ForegroundWindowChangeEvent)");
			}




			System_Foreground::Описатель = null;
		}




		if (Object_Focus::Описатель)
		{
			if (!UnhookWinEvent(Object_Focus::Описатель))
			{
				error_last();

				error("События_Windows::Остановить_Прослушивание() - error in UnhookWinEvent(ObjectFocusEvent)");
			}




			Object_Focus::Описатель = null;
		}
	}
}
