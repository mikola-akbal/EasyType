#include "framework.h"

#include "units\errors.h"

#if defined(_WIN64)
	#define HookLibraryFileName (L"Hook.64.dll")
	#define KeyboardProcedureName ("KeyboardProcedure")
	#define WindowProcedureReturnName ("WindowProcedureReturn")
#else
	#define HookLibraryFileName (L"Hook.32.dll")
	#define KeyboardProcedureName ("_KeyboardProcedure@12")
	#define WindowProcedureReturnName ("_WindowProcedureReturn@12")
#endif

HMODULE HookLibraryHandle = null;

HOOKPROC KeyboardProcedure = null;
HOOKPROC WindowProcedureReturn = null;

bool HookLibraryLoad() {
	if (HookLibraryHandle) return true;

	HookLibraryHandle = LoadLibraryW(HookLibraryFileName);
	if (HookLibraryHandle == null) {
		error_last();
		error(L"HookLibraryLoad() - error in LoadLibraryW(\"", HookLibraryFileName, L"\")");
		return false;
	}

	KeyboardProcedure = (HOOKPROC)GetProcAddress(HookLibraryHandle, KeyboardProcedureName);
	if (KeyboardProcedure == null) {
		error_last();
		error("HookLibraryLoad() - error in GetProcAddress(HookLibraryHandle, ", KeyboardProcedureName, ")");
		return false;
	}

	WindowProcedureReturn = (HOOKPROC)GetProcAddress(HookLibraryHandle, WindowProcedureReturnName);
	if (WindowProcedureReturn == null) {
		error_last();
		error("HookLibraryLoad() - error in GetProcAddress(HookLibraryHandle, ", WindowProcedureReturnName, ")");
		return false;
	}

	return true;
}

proc HookLibraryRelease() {
	if (!HookLibraryHandle) return;

	if (!FreeLibrary(HookLibraryHandle)) {
		error_last();
		error("HookLibraryRelease() - error in FreeLibrary()");
	}

	HookLibraryHandle = null;
}
