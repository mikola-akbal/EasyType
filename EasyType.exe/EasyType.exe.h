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




#include "resource.h"




/// <summary>
/// EasyType
/// </summary>
namespace
EasyType_Exe
{
	/// <summary>
	/// Описатель экземпляра EasyType
	/// </summary>
	extern
	Фреймворк::HINSTANCE
	Описатель_Экземпляра;




	/// <summary>
	/// Иконка приложения EasyType
	/// </summary>
	extern
	Фреймворк::HICON
	Иконка_Приложения;
}




#define WM_Сообщение_Из_Трея (WM_APP + 12)
