#include "framework.h"

#include "HookLibrary.h"

#include "..\units\errors\errors.h"

static HHOOK KeyboardHook = null;

bool KeyboardHookSet() {
	if (KeyboardHook) return true;

	KeyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, HookLibraryHandle, 0);
	if (KeyboardHook == null) {
		error_last();
		error("KeyboardHookSet() - error in SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, HookLibraryHandle, 0)");
		return false;
	}

	return true;
}

proc KeyboardHookRelease() {
	if (!KeyboardHook) return;

	if (!UnhookWindowsHookEx(KeyboardHook)) {
		error_last();
		error("KeyboardHookRelease() - error in UnhookWindowsHookEx(KeyboardHook)");
	}

	KeyboardHook = null;
}
