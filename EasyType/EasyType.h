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




#include "resource.h"




/// <summary>
/// EasyType
/// </summary>
namespace EasyType
{
	/// <summary>
	/// Описатель экземпляра EasyType
	/// </summary>
	extern Framework::HINSTANCE Описатель_Экземпляра;




	/// <summary>
	/// Иконка приложения EasyType
	/// </summary>
	extern Framework::HICON Иконка_Приложения;
}




#define EasyType_Имя_Оконного_Класса (L"EasyType.EAA37DFE85B344BC8E35834635235179")

#define WM_Сообщение_Из_Трея (WM_APP + 12)
