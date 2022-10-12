#include "framework.h"

#include "Hook.Library.h"

#include "units\errors.h"

static HHOOK KeyboardHook = null;
static HHOOK WindowProcedureReturnHook = null;

bool HooksSet() {
	if (!KeyboardHook) {
		KeyboardHook = SetWindowsHookExW(WH_KEYBOARD, Keyboard_Procedure, Hook_Library_Handle, 0);
		if (KeyboardHook == null) {
			error_last();
			error("HooksSet() - error in SetWindowsHookExW(WH_KEYBOARD, Keyboard_Procedure, Hook_Library_Handle, 0)");
			return false;
		}
	}

	if (!WindowProcedureReturnHook) {
		WindowProcedureReturnHook = SetWindowsHookExW(WH_CALLWNDPROCRET, Window_Procedure_Return, Hook_Library_Handle, 0);
		if (WindowProcedureReturnHook == null) {
			error_last();
			error("HooksSet() - error in SetWindowsHookExW(WH_CALLWNDPROCRET, Window_Procedure_Return, Hook_Library_Handle, 0)");
			return false;
		}
	}

	return true;
}

proc Hooks_Release() {
	if (KeyboardHook) {
		if (!UnhookWindowsHookEx(KeyboardHook)) {
			error_last();
			error("Hooks_Release() - error in UnhookWindowsHookEx(KeyboardHook)");
		}

		KeyboardHook = null;
	}

	if (WindowProcedureReturnHook) {
		if (!UnhookWindowsHookEx(WindowProcedureReturnHook)) {
			error_last();
			error("Hooks_Release() - error in UnhookWindowsHookEx(WindowProcedureReturnHook)");
		}

		WindowProcedureReturnHook = null;
	}
}
