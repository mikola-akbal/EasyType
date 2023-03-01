#include "framework.h"

#include "units\errors.h"




#if defined(_WIN64)
	#define Hook_Library_File_Name (L"Hook.64.dll")
	#define Keyboard_Procedure_Name ("Keyboard_Procedure")
	#define Window_Procedure_Return_Name ("Window_Procedure_Return")
#else
	#define Hook_Library_File_Name (L"Hook.32.dll")
	#define Keyboard_Procedure_Name ("_Keyboard_Procedure@12")
	#define Window_Procedure_Return_Name ("_Window_Procedure_Return@12")
#endif




HMODULE Hook_Library_Handle = null;

HOOKPROC Keyboard_Procedure = null;

HOOKPROC Window_Procedure_Return = null;




bool Hook_Library_Load() {
	if (Hook_Library_Handle) return true;

	Hook_Library_Handle = LoadLibraryW(Hook_Library_File_Name);
	if (Hook_Library_Handle == null) {
		error_last();
		error(L"Hook_Library_Load() - error in LoadLibraryW(\"", Hook_Library_File_Name, L"\")");
		return false;
	}

	Keyboard_Procedure = (HOOKPROC)GetProcAddress(Hook_Library_Handle, Keyboard_Procedure_Name);
	if (Keyboard_Procedure == null) {
		error_last();
		error("Hook_Library_Load() - error in GetProcAddress(Hook_Library_Handle, ", Keyboard_Procedure_Name, ")");
		return false;
	}

	Window_Procedure_Return = (HOOKPROC)GetProcAddress(Hook_Library_Handle, Window_Procedure_Return_Name);
	if (Window_Procedure_Return == null) {
		error_last();
		error("Hook_Library_Load() - error in GetProcAddress(Hook_Library_Handle, ", Window_Procedure_Return_Name, ")");
		return false;
	}

	return true;
}




proc Hook_Library_Release() {
	if (!Hook_Library_Handle) return;

	if (!FreeLibrary(Hook_Library_Handle)) {
		error_last();
		error("Hook_Library_Release() - error in FreeLibrary()");
	}

	Hook_Library_Handle = null;
}
