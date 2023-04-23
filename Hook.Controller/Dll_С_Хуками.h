#pragma once




namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"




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
	extern Framework::HMODULE Описатель;




	/// <summary>
	/// Указатель на Keyboard_Procedure()
	/// </summary>
	extern Framework::HOOKPROC Keyboard_Procedure;




	/// <summary>
	/// Указатель на Window_Procedure_Return()
	/// </summary>
	extern Framework::HOOKPROC Window_Procedure_Return;
}
