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




/// <summary>
/// Хук-Контроллер
/// </summary>
namespace Хук_Контроллер
{
	/// <summary>
	/// Описатель экземпляра Хук-Контроллера
	/// </summary>
	extern Framework::HINSTANCE Описатель_Экземпляра;
}
