#include "framework.h"

#include "..\common\generic.h"
#include "..\common\control.h"
#include "..\units\execute\execute.h"
#include "..\units\errors\errors.h"

static uint8 CurrentBitness = 0;

bool KeyboardHookRun() {
	if (!execute(L"HookController64.exe")) return false;
	if (!execute(L"HookController32.exe")) return false;

	return true;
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
	if (!SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)) {
		error("KeyboardHookStop() - error in SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)");
	}

	if (!SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)) {
		error("KeyboardHookStop() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)");
	}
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
