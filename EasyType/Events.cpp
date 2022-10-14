#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"

#include "Update.h"

HWINEVENTHOOK ForegroundWindowChangeEventHook = null;
HWINEVENTHOOK ObjectFocusEventHook = null;




static proc __stdcall ForegroundWindowChangeEventProcedure(
	HWINEVENTHOOK hWinEventHook,
	DWORD event,
	HWND hwnd,
	LONG idObject,
	LONG idChild,
	DWORD idEventThread,
	DWORD dwmsEventTime
) {
	Update();
}




static proc __stdcall ObjectFocusEventProcedure(
	HWINEVENTHOOK hWinEventHook,
	DWORD event,
	HWND hwnd,
	LONG idObject,
	LONG idChild,
	DWORD idEventThread,
	DWORD dwmsEventTime
) {
	Update();
}




bool Events_Listen() {
	ForegroundWindowChangeEventHook = SetWinEventHook(
		EVENT_SYSTEM_FOREGROUND,				/* eventMin */
		EVENT_SYSTEM_FOREGROUND,				/* eventMax */
		NULL,									/* hmodWinEventProc */
		ForegroundWindowChangeEventProcedure,	/* pfnWinEventProc */
		0,										/* idProcess - 0 - events from all processes on the current desktop */
		0,										/* idThread - 0 - associated with all existing threads on the current desktop */
		WINEVENT_OUTOFCONTEXT					/* dwFlags */
	);

	if (!ForegroundWindowChangeEventHook) {
		error_last();
		error("Events_Listen() - error in SetWinEventHook(ForegroundWindowChangeEvent)");
		return false;
	}

	ObjectFocusEventHook = SetWinEventHook(
		EVENT_OBJECT_FOCUS,			/* eventMin */
		EVENT_OBJECT_FOCUS,			/* eventMax */
		NULL,						/* hmodWinEventProc */
		ObjectFocusEventProcedure,	/* pfnWinEventProc */
		0,							/* idProcess - 0 - events from all processes on the current desktop */
		0,							/* idThread - 0 - associated with all existing threads on the current desktop */
		WINEVENT_OUTOFCONTEXT		/* dwFlags */
	);

	if (!ObjectFocusEventHook) {
		error_last();
		error("Events_Listen() - error in SetWinEventHook(ObjectFocusEvent)");
		return false;
	}

	return true;
}




proc Events_Release() {
	if (ForegroundWindowChangeEventHook) {
		if (!UnhookWinEvent(ForegroundWindowChangeEventHook)) {
			error_last();
			error("Events_Release() - error in UnhookWinEvent(ForegroundWindowChangeEvent)");
		}

		ForegroundWindowChangeEventHook = null;
	}

	if (ObjectFocusEventHook) {
		if (!UnhookWinEvent(ObjectFocusEventHook)) {
			error_last();
			error("Events_Release() - error in UnhookWinEvent(ObjectFocusEvent)");
		}

		ObjectFocusEventHook = null;
	}
}
