#pragma once




namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Generic.h"




/// <summary>
/// Dll с хуками
/// </summary>
namespace Dll_С_Хуками
{
	/// <summary>
	/// Загружает Dll с хуками
	/// </summary>
	proc Загрузить();




	/// <summary>
	/// Освобождает Dll с хуками
	/// </summary>
	proc Освободить();




	/// <summary>
	/// Описатель Dll с хуками
	/// </summary>
	extern Фреймворк::HMODULE Описатель;




	/// <summary>
	/// Указатель на Keyboard_Procedure()
	/// </summary>
	extern Фреймворк::HOOKPROC Keyboard_Procedure;




	/// <summary>
	/// Указатель на Window_Procedure_Return()
	/// </summary>
	extern Фреймворк::HOOKPROC Window_Procedure_Return;
}
