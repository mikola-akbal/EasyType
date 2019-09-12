#include "framework.h"

#include "..\..\units\common\generic.h"
#include "..\..\units\execute\execute.h"
#include "..\..\units\errors\errors.h"
#include "..\..\units\threads\threads.h"
#include "..\..\units\memory\memory.h"
#include "..\..\units\time\time.h"

#include "..\communication\communication.h"

static bool Started = false;

bool HooksRun() {
	if (Started) return true;

	bool Result = true;

	if (!execute(L"HookController64.exe")) { Result = false; }
	if (!execute(L"HookController32.exe")) { Result = false; }

	Started = true;

	return Result;
}

typedef struct {
	const wchar_t * WindowClassName;
	UINT Message;
} DelayedMessage;

static uint32 DeliverControlMessage(generic * argument) {
	DelayedMessage * delayedMessage = (DelayedMessage *)argument;

	do {
		uint64 TimeBegin;
		if (!milliseconds_since_unix_epoch(&TimeBegin)) {
			error("DeliverControlMessage() - error in milliseconds_since_unix_epoch(TimeBegin)");
			break;
		}

		while(true) {
			uint64 TimeNow;
			if (!milliseconds_since_unix_epoch(&TimeNow)) {
				error("DeliverControlMessage() - error in milliseconds_since_unix_epoch(TimeNow)");
				break;
			}

			uint64 Elapsed = TimeNow - TimeBegin;

			if (Elapsed > 5 * 1000) {
				error(L"DeliverControlMessage() - окно с классом \"", delayedMessage->WindowClassName, L"\" так и не появилось");
				break;
			}

			HWND ControlWindow = FindWindowW(delayedMessage->WindowClassName, null);
			if (!ControlWindow) {
				thread_sleep(50);
				continue;
			}

			SendMessageW(ControlWindow, delayedMessage->Message, 0, 0);
			break;
		}
	} while (0);

	memory_free(delayedMessage);

	return 0;
}

static bool SendMessageToControlWindow(const wchar_t * WindowClassName, UINT Message) {
	HWND ControlWindow = FindWindowW(WindowClassName, null);
	if (!ControlWindow) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как HookController32/64.exe успевают создать контрольные окна
		 *
		 * Создаём поток, который доставит сообщение, как только окно будет создано
		*/

		DelayedMessage * delayedMessage = (DelayedMessage *)memory_allocate(sizeof(DelayedMessage));
		if (!delayedMessage) {
			error("SendMessageToControlWindow() - error in memory_allocate()");
			return false;
		}

		delayedMessage->WindowClassName = WindowClassName;
		delayedMessage->Message = Message;

		if (!thread_create(DeliverControlMessage, delayedMessage)) {
			memory_free(delayedMessage);
			return false;
		}

		return true;
	}

	SendMessageW(ControlWindow, Message, 0, 0);

	return true;
}

proc HooksStop() {
	if (!Started) return;

	if (!SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)");
	}

	if (!SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)");
	}

	Started = false;
}

static uint8 CurrentBitness = 0;

static proc SetBitness(uint8 Bitness) {
	if (Bitness != CurrentBitness) {
		if (Bitness == 64) {
			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController32WindowClassName, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController64WindowClassName, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController64WindowClassName, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController32WindowClassName, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		CurrentBitness = Bitness;
	}
}

proc HooksUpdate() {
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
		error("HooksUpdate() - GetWindowThreadProcessId() returned ProcessId == 0");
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
		error("HooksUpdate() - error in OpenProcess()");
		return;
	}

	/* Wow64 - Это 32-битный процесс, запущенный на 64-битной платформе
	*/
	BOOL Wow64Process;
	if (!IsWow64Process(ProcessHandle, &Wow64Process)) {
		error_last();
		error("HooksUpdate() - error in IsWow64Process()");
		CloseHandle(ProcessHandle);
		return;
	}

	CloseHandle(ProcessHandle);

	if (Wow64Process) {
		SetBitness(32);
	}
	else {
		SetBitness(64);
	}
}
