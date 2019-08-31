#include "framework.h"

#include "HookLibrary.h"

#include "..\units\errors\errors.h"

static HHOOK GetMessageHook = null;

bool GetMessageHookSet() {
	if (GetMessageHook) return true;

	GetMessageHook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageProcedure, HookLibraryHandle, 0);
	if (GetMessageHook == null) {
		error_last();
		error("GetMessageHookSet() - error in SetWindowsHookExW(WH_GETMESSAGE, GetMessageProcedure, HookLibraryHandle, 0)");
		return false;
	}

	return true;
}

proc GetMessageHookRelease() {
	if (!GetMessageHook) return;

	if (!UnhookWindowsHookEx(GetMessageHook)) {
		error_last();
		error("GetMessageHookRelease() - error in UnhookWindowsHookEx(GetMessageHook)");
	}

	GetMessageHook = null;
}
