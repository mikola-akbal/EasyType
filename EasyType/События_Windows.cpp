//#include "framework.h"
//
//#include "units\generic.h"
//#include "units\errors.h"
//
//#include "Обновление_Индикации.h"
//
//
//
//
//HWINEVENTHOOK Перехватчик_События_Foreground_Window_Change = null;
//
//HWINEVENTHOOK Перехватчик_События_Object_Focus = null;
//
//
//
//
//static proc __stdcall Процедура_События_Foreground_Window_Change(
//	HWINEVENTHOOK hWinEventHook,
//	DWORD event,
//	HWND hwnd,
//	LONG idObject,
//	LONG idChild,
//	DWORD idEventThread,
//	DWORD dwmsEventTime
//)
//{
//	Обновить_Индикацию();
//}
//
//
//
//
//static proc __stdcall Процедура_События_Object_Focus(
//	HWINEVENTHOOK hWinEventHook,
//	DWORD event,
//	HWND hwnd,
//	LONG idObject,
//	LONG idChild,
//	DWORD idEventThread,
//	DWORD dwmsEventTime
//)
//{
//	Обновить_Индикацию();
//}
//
//
//
//
//bool События_Windows_Прослушивать() {
//	Перехватчик_События_Foreground_Window_Change = SetWinEventHook(
//		EVENT_SYSTEM_FOREGROUND,				/* eventMin */
//		EVENT_SYSTEM_FOREGROUND,				/* eventMax */
//		NULL,									/* hmodWinEventProc */
//		Процедура_События_Foreground_Window_Change,	/* pfnWinEventProc */
//		0,										/* idProcess - 0 - events from all processes on the current desktop */
//		0,										/* idThread - 0 - associated with all existing threads on the current desktop */
//		WINEVENT_OUTOFCONTEXT					/* dwFlags */
//	);
//
//	if (!Перехватчик_События_Foreground_Window_Change) {
//		error_last();
//
//		error("События_Windows_Прослушивать() - error in SetWinEventHook(ForegroundWindowChangeEvent)");
//
//		return false;
//	}
//
//
//
//
//	Перехватчик_События_Object_Focus = SetWinEventHook(
//		EVENT_OBJECT_FOCUS,			/* eventMin */
//		EVENT_OBJECT_FOCUS,			/* eventMax */
//		NULL,						/* hmodWinEventProc */
//		Процедура_События_Object_Focus,	/* pfnWinEventProc */
//		0,							/* idProcess - 0 - events from all processes on the current desktop */
//		0,							/* idThread - 0 - associated with all existing threads on the current desktop */
//		WINEVENT_OUTOFCONTEXT		/* dwFlags */
//	);
//
//	if (!Перехватчик_События_Object_Focus) {
//		error_last();
//
//		error("События_Windows_Прослушивать() - error in SetWinEventHook(ObjectFocusEvent)");
//
//		return false;
//	}
//
//
//
//
//	return true;
//}
//
//
//
//
//proc События_Windows_Прекратить_Прослушивание() {
//	if (Перехватчик_События_Foreground_Window_Change) {
//		if (!UnhookWinEvent(Перехватчик_События_Foreground_Window_Change)) {
//			error_last();
//
//			error("События_Windows_Прекратить_Прослушивание() - error in UnhookWinEvent(ForegroundWindowChangeEvent)");
//		}
//
//		Перехватчик_События_Foreground_Window_Change = null;
//	}
//
//
//
//
//	if (Перехватчик_События_Object_Focus) {
//		if (!UnhookWinEvent(Перехватчик_События_Object_Focus)) {
//			error_last();
//
//			error("События_Windows_Прекратить_Прослушивание() - error in UnhookWinEvent(ObjectFocusEvent)");
//		}
//
//		Перехватчик_События_Object_Focus = null;
//	}
//}
