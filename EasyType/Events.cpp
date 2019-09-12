#include "framework.h"
#include "Hooks.h"
#include "TrayIcon.h"

#include "..\..\units\common\generic.h"
#include "..\..\units\errors\errors.h"

static struct {
	HWINEVENTHOOK Hook = null;
	DWORD LastThreadId = 0;
} ForegroundWindowChangeEvent;

static struct {
	HWINEVENTHOOK Hook = null;
	DWORD LastThreadId = 0;
} ObjectFocusEvent;

static proc __stdcall ForegroundWindowChangeEventProcedure(
	HWINEVENTHOOK hWinEventHook,
	DWORD event,
	HWND hwnd,
	LONG idObject,
	LONG idChild,
	DWORD idEventThread,
	DWORD dwmsEventTime
) {
	/* ≈сли событие от того же потока, что и перед этим,
	 * то не делаем ничего - событие от дочернего окна.
	 * ѕоток тот же - процесс тот же - битность та же.
	*/
	if (idEventThread == ForegroundWindowChangeEvent.LastThreadId) {
		return;
	}

	HooksUpdate();

	ForegroundWindowChangeEvent.LastThreadId = idEventThread;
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
	/* ≈сли событие от того же потока, что и перед этим,
	 * то не делаем ничего - событие от дочернего окна.
	 * ѕоток тот же - €зык ввода тот же.
	*/
	if (idEventThread == ObjectFocusEvent.LastThreadId) {
		return;
	}

	TrayIconUpdate();

	ObjectFocusEvent.LastThreadId = idEventThread;
}

bool EventsListen() {
	ForegroundWindowChangeEvent.Hook = SetWinEventHook(
		EVENT_SYSTEM_FOREGROUND,				/* eventMin */
		EVENT_SYSTEM_FOREGROUND,				/* eventMax */
		NULL,									/* hmodWinEventProc */
		ForegroundWindowChangeEventProcedure,	/* pfnWinEventProc */
		0,										/* idProcess - 0 - events from all processes on the current desktop */
		0,										/* idThread - 0 - associated with all existing threads on the current desktop */
		WINEVENT_OUTOFCONTEXT					/* dwFlags */
	);

	if (!ForegroundWindowChangeEvent.Hook) {
		error_last();
		error("EventsListen() - error in SetWinEventHook(ForegroundWindowChangeEvent)");
		return false;
	}

	ObjectFocusEvent.Hook = SetWinEventHook(
		EVENT_OBJECT_FOCUS,			/* eventMin */
		EVENT_OBJECT_FOCUS,			/* eventMax */
		NULL,						/* hmodWinEventProc */
		ObjectFocusEventProcedure,	/* pfnWinEventProc */
		0,							/* idProcess - 0 - events from all processes on the current desktop */
		0,							/* idThread - 0 - associated with all existing threads on the current desktop */
		WINEVENT_OUTOFCONTEXT		/* dwFlags */
	);

	if (!ObjectFocusEvent.Hook) {
		error_last();
		error("EventsListen() - error in SetWinEventHook(ObjectFocusEvent)");
		return false;
	}

	return true;
}

proc EventsRelease() {
	if (ForegroundWindowChangeEvent.Hook) {
		if (!UnhookWinEvent(ForegroundWindowChangeEvent.Hook)) {
			error_last();
			error("EventsRelease() - error in UnhookWinEvent(ForegroundWindowChangeEvent)");
		}

		ForegroundWindowChangeEvent.Hook = null;
	}

	if (ObjectFocusEvent.Hook) {
		if (!UnhookWinEvent(ObjectFocusEvent.Hook)) {
			error_last();
			error("EventsRelease() - error in UnhookWinEvent(ObjectFocusEvent)");
		}

		ObjectFocusEvent.Hook = null;
	}
}
