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




#include "Units\Исключение.h"




/// <summary>
/// Окно EasyType
/// </summary>
namespace Окно_EasyType
{
	/// <summary>
	/// Исключение окна EasyType
	/// </summary>
	class Исключение_Окна_EasyType : public Исключение
	{
		public: Исключение_Окна_EasyType() : Исключение()
		{
			Имя_Типа = L"Исключение_Окна_EasyType";
		}
	};




	/// <summary>
	/// Отправить сообщение окну EasyType
	/// </summary>
	proc Отправить_Сообщение(readonly Framework::UINT Сообщение, readonly Framework::WPARAM wParam, readonly Framework::LPARAM lParam);




	/// <summary>
	/// Отправить сообщение окну EasyType
	/// </summary>
	proc Отправить_Сообщение(readonly Framework::UINT Сообщение);
}
