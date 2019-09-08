#include "framework.h"

#include "..\common\generic.h"
#include "..\common\common.h"
#include "..\units\execute\execute.h"
#include "..\units\errors\errors.h"

static bool Started = false;

bool HooksRun() {
	if (Started) return true;

	bool Result = true;

	if (!execute(L"HookController64.exe")) { Result = false; }
	if (!execute(L"HookController32.exe")) { Result = false; }

	Started = true;

	return Result;
}

static bool SendMessageToControlWindow(const wchar_t * WindowClassName, UINT Message) {
	HWND ControlWindow = FindWindowW(WindowClassName, null);
	if (!ControlWindow) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как HookController32/64.exe эти окна управления успевают создать
		*/
		error_last();
		error(L"SendMessageToControlWindow() - не найдено окно с классом \"", WindowClassName, L"\"");
		return false;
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
