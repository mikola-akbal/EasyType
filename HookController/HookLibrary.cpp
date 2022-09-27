#include "framework.h"

#include "..\..\M.low.level\units\errors\errors.h"

#if defined(_WIN64)
	#define HookLibraryFileName (L"Hook64.dll")
	#define KeyboardProcedureName ("KeyboardProcedure")
	#define WindowProcedureName ("WindowProcedure")
	#define WindowProcedureReturnName ("WindowProcedureReturn")
#else
	#define HookLibraryFileName (L"Hook32.dll")
	#define KeyboardProcedureName ("_KeyboardProcedure@12")
	#define WindowProcedureName ("_WindowProcedure@12")
	#define WindowProcedureReturnName ("_WindowProcedureReturn@12")
#endif

HMODULE HookLibraryHandle = null;

HOOKPROC KeyboardProcedure = null;
HOOKPROC WindowProcedure = null;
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

	WindowProcedure = (HOOKPROC)GetProcAddress(HookLibraryHandle, WindowProcedureName);
	if (WindowProcedure == null) {
		error_last();
		error("HookLibraryLoad() - error in GetProcAddress(HookLibraryHandle, ", WindowProcedureName, ")");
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
