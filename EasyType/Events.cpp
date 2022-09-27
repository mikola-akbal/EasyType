#include "framework.h"

#include "..\..\M.low.level\common\generic.h"
#include "..\..\M.low.level\units\errors\errors.h"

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

bool EventsListen() {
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
		error("EventsListen() - error in SetWinEventHook(ForegroundWindowChangeEvent)");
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
		error("EventsListen() - error in SetWinEventHook(ObjectFocusEvent)");
		return false;
	}

	return true;
}

proc EventsRelease() {
	if (ForegroundWindowChangeEventHook) {
		if (!UnhookWinEvent(ForegroundWindowChangeEventHook)) {
			error_last();
			error("EventsRelease() - error in UnhookWinEvent(ForegroundWindowChangeEvent)");
		}

		ForegroundWindowChangeEventHook = null;
	}

	if (ObjectFocusEventHook) {
		if (!UnhookWinEvent(ObjectFocusEventHook)) {
			error_last();
			error("EventsRelease() - error in UnhookWinEvent(ObjectFocusEvent)");
		}

		ObjectFocusEventHook = null;
	}
}
