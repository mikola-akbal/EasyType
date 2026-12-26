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
/// Dll с хуком
/// </summary>
namespace
Dll_С_Хуком
{
	/// <summary>
	/// Исключение Dll с хуком
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Dll_С_Хуком::Исключение";
		}
	};




	/// <summary>
	/// Загружает Dll с хуком
	/// </summary>
	proc
	Загрузить();




	/// <summary>
	/// Освобождает Dll с хуком
	/// </summary>
	proc
	Освободить();




	/// <summary>
	/// Описатель Dll с хуком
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
}
