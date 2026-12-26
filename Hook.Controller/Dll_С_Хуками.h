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
namespace
Dll_С_Хуками
{
	/// <summary>
	/// Исключение Dll с хуками
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Dll_С_Хуками::Исключение";
		}
	};




	/// <summary>
	/// Загружает Dll с хуками
	/// </summary>
	proc
	Загрузить();




	/// <summary>
	/// Освобождает Dll с хуками
	/// </summary>
	proc
	Освободить();




	/// <summary>
	/// Описатель Dll с хуками
	/// </summary>
	extern
	Фреймворк::HMODULE
	Описатель;




	/// <summary>
	/// Указатель на Low_Level_Keyboard_Procedure()
	/// </summary>
	extern
	Фреймворк::HOOKPROC
	Low_Level_Keyboard_Procedure;




	/// <summary>
	/// Указатель на Keyboard_Procedure()
	/// </summary>
	extern
	Фреймворк::HOOKPROC
	Keyboard_Procedure;
}
