#include "framework.h"
#include "KeyboardHook.h"

#include "..\common\generic.h"
#include "..\units\errors\errors.h"

static HWINEVENTHOOK EventHook = null;
static DWORD LastThreadId = 0;

static proc __stdcall EventProcedure(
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
	if (idEventThread == LastThreadId) {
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

	LastThreadId = idEventThread;
}

bool ForegroundWindowChangeEventListen() {
	EventHook = SetWinEventHook(
		EVENT_SYSTEM_FOREGROUND,	/* eventMin */
		EVENT_SYSTEM_FOREGROUND,	/* eventMax */
		NULL,						/* hmodWinEventProc */
		EventProcedure,				/* pfnWinEventProc */
		0,							/* idProcess - 0 - events from all processes on the current desktop */
		0,							/* idThread - 0 - associated with all existing threads on the current desktop */
		WINEVENT_OUTOFCONTEXT		/* dwFlags */
	);

	if (!EventHook) {
		error_last();
		error("ForegroundWindowListen() - error in SetWinEventHook()");
		return false;
	}

	return true;
}

proc ForegroundWindowChangeEventRelease() {
	if (EventHook) {
		if (!UnhookWinEvent(EventHook)) {
			error_last();
			error("ForegroundWindowRelease() - error in UnhookWinEvent()");
		}

		EventHook = null;
	}
}
