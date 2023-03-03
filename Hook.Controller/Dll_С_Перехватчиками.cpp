#include "framework.h"

#include "units\errors.h"




namespace Dll_С_Перехватчиками
{
	#if defined(_WIN64)
		#define Имя_Файла (L"Hook.64.dll")

		#define Keyboard_Procedure_Имя ("Keyboard_Procedure")

		#define Window_Procedure_Return_Имя ("Window_Procedure_Return")
	#else
		#define Имя_Файла (L"Hook.32.dll")

		#define Keyboard_Procedure_Имя ("_Keyboard_Procedure@12")

		#define Window_Procedure_Return_Имя ("_Window_Procedure_Return@12")
	#endif




	HMODULE Описатель = null;

	HOOKPROC Keyboard_Procedure = null;

	HOOKPROC Window_Procedure_Return = null;




	bool Загрузить()
	{
		if (Описатель)
		{
			return true;
		}




		Описатель = LoadLibraryW(Имя_Файла);

		if (Описатель == null)
		{
			error_last();

			error(L"Dll_С_Перехватчиками::Загрузить() - error in LoadLibraryW(\"", Имя_Файла, L"\")");

			return false;
		}




		Keyboard_Procedure = (HOOKPROC)GetProcAddress(Описатель, Keyboard_Procedure_Имя);

		if (Keyboard_Procedure == null)
		{
			error_last();

			error(L"Dll_С_Перехватчиками::Загрузить() - error in GetProcAddress()");

			error("Keyboard_Procedure Name = ", Keyboard_Procedure_Имя);

			return false;
		}




		Window_Procedure_Return = (HOOKPROC)GetProcAddress(Описатель, Window_Procedure_Return_Имя);

		if (Window_Procedure_Return == null)
		{
			error_last();

			error(L"Dll_С_Перехватчиками::Загрузить() - error in GetProcAddress()");

			error("Window_Procedure_Return Name = ", Window_Procedure_Return_Имя);

			return false;
		}




		return true;
	}




	proc Освободить()
	{
		if (!Описатель)
		{
			return;
		}




		if (!FreeLibrary(Описатель))
		{
			error_last();

			error(L"Dll_С_Перехватчиками::Освободить() - error in FreeLibrary()");
		}

		Описатель = null;
	}
}
