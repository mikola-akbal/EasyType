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
/// Окно коммуникации
/// </summary>
namespace Окно_Коммуникации
{
	/// <summary>
	/// Создаёт окно коммуникации
	/// </summary>
	proc Создать();




	/// <summary>
	/// Закрывает окно коммуникации
	/// </summary>
	proc Закрыть();




	/// <summary>
	/// Описатель окна коммуникации
	/// </summary>
	extern Framework::HWND Описатель;
}
