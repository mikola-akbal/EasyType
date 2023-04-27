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
/// Иконка в трее
/// </summary>
namespace Иконка_В_Трее
{
	/// <summary>
	/// Создаёт иконку в трее, если она ещё не создана
	/// </summary>
	proc
	Создать();




	/// <summary>
	/// Освобождает иконку в трее, если она есть
	/// </summary>
	proc
	Освободить();




	/// <summary>
	/// Устанавливает иконку, соответствующую раскладке клавиатуры
	/// </summary>
	proc
	Установить(readonly Framework::HKL Раскладка_Клавиатуры);




	/// <summary>
	/// Устанавливает иконку неизвестной раскладки клавиатуры
	/// </summary>
	proc
	Установить_Неизвестную();
}
