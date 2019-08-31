#include "framework.h"

#include "HookLibrary.h"

#include "..\units\errors\errors.h"

static HHOOK WindowProcedureHook = null;

bool WindowProcedureHookSet() {
	if (WindowProcedureHook) return true;

	WindowProcedureHook = SetWindowsHookExW(WH_CALLWNDPROC, WindowProcedure, HookLibraryHandle, 0);
	if (WindowProcedureHook == null) {
		error_last();
		error("WindowProcedureHookSet() - error in SetWindowsHookExW(WH_CALLWNDPROC, WindowProcedure, HookLibraryHandle, 0)");
		return false;
	}

	return true;
}

proc WindowProcedureHookRelease() {
	if (!WindowProcedureHook) return;

	if (!UnhookWindowsHookEx(WindowProcedureHook)) {
		error_last();
		error("WindowProcedureHookRelease() - error in UnhookWindowsHookEx(WindowProcedureHook)");
	}

	WindowProcedureHook = null;
}
