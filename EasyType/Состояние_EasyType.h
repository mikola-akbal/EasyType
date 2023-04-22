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
/// Состояние EasyType.
/// 
/// Обновление состояния EasyType (битность хуков, иконка)
/// в соответствии с битностью активного процесса и текущей раскладкой.
/// </summary>
namespace Состояние_EasyType
{
	/// <summary>
	/// Инициализирует Состояние EasyType
	/// </summary>
	proc Инициализировать();




	/// <summary>
	/// Освобождает Состояние EasyType
	/// </summary>
	/// <returns></returns>
	proc Освободить();




	/// <summary>
	/// Обновляет состояние EasyType (битность хуков, иконка)
	/// в соответствии с битностью активного процесса и текущей раскладкой
	/// </summary>
	proc Обновить(Framework::DWORD Id_Потока_Ввода);
}
