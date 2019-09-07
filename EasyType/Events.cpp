#include "framework.h"
#include "KeyboardHook.h"
#include "TrayIcon.h"

#include "..\common\generic.h"
#include "..\units\errors\errors.h"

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
	/* Если событие от того же потока, что и перед этим,
	 * то не делаем ничего - событие от дочернего окна.
	 * Поток тот же - процесс тот же - битность та же.
	*/
	if (idEventThread == ForegroundWindowChangeEvent.LastThreadId) {
		return;
	}

	HWND ForegroundWindowHandle = GetForegroundWindow();

	/* The foreground window can be NULL in certain circumstances,
	 * such as when a window is losing activation
	*/
	if (!ForegroundWindowHandle) {
		return;
	}

	DWORD ProcessId = 0;
	DWORD ThreadId = GetWindowThreadProcessId(ForegroundWindowHandle, &ProcessId);

	if (ProcessId == 0) {
		error_last();
		error("EventProcedure() - GetWindowThreadProcessId() returned ProcessId == 0");
		return;
	}

	HANDLE ProcessHandle = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, ProcessId);
	if (!ProcessHandle) {
		/* Иногда возникает эта ошибка
		 * Видимо, доступ к каким-то системным процессам
		 * Не записываем
		*/
		if (GetLastError() == ERROR_ACCESS_DENIED) {
			return;
		}

		error_last();
		error("EventProcedure() - error in OpenProcess()");
		return;
	}

	/* Wow64 - Это 32-битный процесс, запущенный на 64-битной платформе
	*/
	BOOL Wow64Process;
	if (!IsWow64Process(ProcessHandle, &Wow64Process)) {
		error_last();
		error("EventProcedure() - error in IsWow64Process()");
		CloseHandle(ProcessHandle);
		return;
	}

	CloseHandle(ProcessHandle);

	if (Wow64Process) {
		KeyboardHookBitness(32);
	}
	else {
		KeyboardHookBitness(64);
	}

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
	/* Если событие от того же потока, что и перед этим,
	 * то не делаем ничего - событие от дочернего окна.
	 * Поток тот же - язык ввода тот же.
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
