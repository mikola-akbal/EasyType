#include "framework.h"

#include "HookLibrary.h"

#include "..\..\M.low.level\units\errors\errors.h"

static HHOOK KeyboardHook = null;
static HHOOK WindowProcedureHook = null;
static HHOOK WindowProcedureReturnHook = null;

bool HooksSet() {
	if (!KeyboardHook) {
		KeyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, HookLibraryHandle, 0);
		if (KeyboardHook == null) {
			error_last();
			error("HooksSet() - error in SetWindowsHookExW(WH_KEYBOARD, KeyboardProcedure, HookLibraryHandle, 0)");
			return false;
		}
	}

	if (!WindowProcedureHook) {
		WindowProcedureHook = SetWindowsHookExW(WH_CALLWNDPROC, WindowProcedure, HookLibraryHandle, 0);
		if (WindowProcedureHook == null) {
			error_last();
			error("HooksSet() - error in SetWindowsHookExW(WH_CALLWNDPROC, WindowProcedure, HookLibraryHandle, 0)");
			return false;
		}
	}

	if (!WindowProcedureReturnHook) {
		WindowProcedureReturnHook = SetWindowsHookExW(WH_CALLWNDPROCRET, WindowProcedureReturn, HookLibraryHandle, 0);
		if (WindowProcedureReturnHook == null) {
			error_last();
			error("HooksSet() - error in SetWindowsHookExW(WH_CALLWNDPROCRET, WindowProcedureReturn, HookLibraryHandle, 0)");
			return false;
		}
	}

	return true;
}

proc HooksRelease() {
	if (KeyboardHook) {
		if (!UnhookWindowsHookEx(KeyboardHook)) {
			error_last();
			error("HooksRelease() - error in UnhookWindowsHookEx(KeyboardHook)");
		}

		KeyboardHook = null;
	}

	if (WindowProcedureHook) {
		if (!UnhookWindowsHookEx(WindowProcedureHook)) {
			error_last();
			error("HooksRelease() - error in UnhookWindowsHookEx(WindowProcedureHook)");
		}

		WindowProcedureHook = null;
	}

	if (WindowProcedureReturnHook) {
		if (!UnhookWindowsHookEx(WindowProcedureReturnHook)) {
			error_last();
			error("HooksRelease() - error in UnhookWindowsHookEx(WindowProcedureReturnHook)");
		}

		WindowProcedureReturnHook = null;
	}
}
