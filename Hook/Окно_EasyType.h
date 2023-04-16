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
/// Окно EasyType
/// </summary>
namespace Окно_EasyType
{
	/// <summary>
	/// Отправить сообщение окну EasyType
	/// </summary>
	bool Отправить_Сообщение(Framework::UINT Сообщение, Framework::WPARAM wParam, Framework::LPARAM lParam);




	/// <summary>
	/// Отправить сообщение окну EasyType
	/// </summary>
	bool Отправить_Сообщение(Framework::UINT Сообщение);
}
