#include "framework.h"

#include "..\common\generic.h"
#include "..\common\common.h"
#include "..\units\execute\execute.h"
#include "..\units\errors\errors.h"

static uint8 CurrentBitness = 0;
static bool Started = false;

bool KeyboardHookRun() {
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
		error_last();
		error(L"SendMessageToControlWindow() - не найдено окно с классом \"", L"WindowClassName", L"\"");
		return false;
	}

	SendMessageW(ControlWindow, Message, 0, 0);

	return true;
}

proc KeyboardHookStop() {
	if (!Started) return;

	if (!SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)) {
		error("KeyboardHookStop() - error in SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)");
	}

	if (!SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)) {
		error("KeyboardHookStop() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)");
	}

	Started = false;
}

proc KeyboardHookBitness(uint8 Bitness) {
	if (Bitness != CurrentBitness) {
		if (Bitness == 64) {
			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error("KeyboardHookBitness() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error("KeyboardHookBitness() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)");
			}
		}
		else { /* 32 bit */
			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error("KeyboardHookBitness() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error("KeyboardHookBitness() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)");
			}
		}

		CurrentBitness = Bitness;
	}
}
