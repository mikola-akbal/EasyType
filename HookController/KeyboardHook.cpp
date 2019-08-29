#include "framework.h"

#include "..\units\errors\errors.h"

#if defined(_WIN64)
	#define DllFileName (L"Hook64.dll")
	#define KeyboardProcedureName ("KeyboardLayoutSwitcher")
#else
	#define DllFileName (L"Hook32.dll")
	#define KeyboardProcedureName ("_KeyboardLayoutSwitcher@12")
#endif

static HMODULE DllHandle = null;
static HHOOK KeyboardHook = null;

bool KeyboardHookSet() {
	if (KeyboardHook) {
		return true;
	}

	DllHandle = LoadLibraryW(DllFileName);
	if (DllHandle == null) {
		error_last();
		error("KeyboardHookSet() - error in LoadLibraryW(DllFileName)");
		return false;
	}

	HOOKPROC KeyboardProcedure = (HOOKPROC)GetProcAddress(DllHandle, KeyboardProcedureName);
	if (KeyboardProcedure == null) {
		error_last();
		error("KeyboardHookSet() - error in GetProcAddress(DllHandle, KeyboardProcedureName)");
		return false;
	}

	KeyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, DllHandle, 0);
	if (KeyboardHook == null) {
		error_last();
		error("KeyboardHookSet() - error in SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, DllHandle, 0)");
		return false;
	}

	return true;
}

proc KeyboardHookRelease() {
	if (KeyboardHook) {
		if (!UnhookWindowsHookEx(KeyboardHook)) {
			error_last();
			error("KeyboardHookRelease() - error in UnhookWindowsHookEx(KeyboardHook)");
		}

		KeyboardHook = null;
	}

	if (DllHandle) {
		FreeLibrary(DllHandle);
		DllHandle = null;
	}
}
