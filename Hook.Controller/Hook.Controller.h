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




/// <summary>
/// Хук-контроллер
/// </summary>
namespace
Хук_Контроллер
{
	/// <summary>
	/// Описатель экземпляра Хук-контроллера
	/// </summary>
	extern
	Фреймворк::HINSTANCE
	Описатель_Экземпляра;
}
