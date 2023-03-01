#include "framework.h"

#include "units\errors.h"




#if defined(_WIN64)
	#define Dll_С_Перехватчиками_Имя_Файла (L"Hook.64.dll")

	#define Keyboard_Procedure_Имя ("Keyboard_Procedure")

	#define Window_Procedure_Return_Имя ("Window_Procedure_Return")
#else
	#define Dll_С_Перехватчиками_Имя_Файла (L"Hook.32.dll")

	#define Keyboard_Procedure_Имя ("_Keyboard_Procedure@12")

	#define Window_Procedure_Return_Имя ("_Window_Procedure_Return@12")
#endif




HMODULE Описатель_Dll_С_Перехватчиками = null;

HOOKPROC Keyboard_Procedure = null;

HOOKPROC Window_Procedure_Return = null;




bool Dll_С_Перехватчиками_Загрузить() {
	if (Описатель_Dll_С_Перехватчиками) return true;




	Описатель_Dll_С_Перехватчиками = LoadLibraryW(Dll_С_Перехватчиками_Имя_Файла);

	if (Описатель_Dll_С_Перехватчиками == null) {
		error_last();

		error(L"Dll_С_Перехватчиками_Загрузить() - error in LoadLibraryW(\"", Dll_С_Перехватчиками_Имя_Файла, L"\")");

		return false;
	}




	Keyboard_Procedure = (HOOKPROC)GetProcAddress(Описатель_Dll_С_Перехватчиками, Keyboard_Procedure_Имя);

	if (Keyboard_Procedure == null) {
		error_last();

		error("Dll_С_Перехватчиками_Загрузить() - error in GetProcAddress(Описатель_Dll_С_Перехватчиками, ", Keyboard_Procedure_Имя, ")");

		return false;
	}




	Window_Procedure_Return = (HOOKPROC)GetProcAddress(Описатель_Dll_С_Перехватчиками, Window_Procedure_Return_Имя);

	if (Window_Procedure_Return == null) {
		error_last();

		error("Dll_С_Перехватчиками_Загрузить() - error in GetProcAddress(Описатель_Dll_С_Перехватчиками, ", Window_Procedure_Return_Имя, ")");

		return false;
	}




	return true;
}




proc Dll_С_Перехватчиками_Освободить() {
	if (!Описатель_Dll_С_Перехватчиками) return;




	if (!FreeLibrary(Описатель_Dll_С_Перехватчиками)) {
		error_last();

		error("Dll_С_Перехватчиками_Освободить() - error in FreeLibrary()");
	}

	Описатель_Dll_С_Перехватчиками = null;
}
