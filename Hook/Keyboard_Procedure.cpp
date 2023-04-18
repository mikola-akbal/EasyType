namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Units\errors.h"




#include "..\Коммуникация\Коммуникация.h"

#include ".\Окно_EasyType.h"
#include ".\Раскладки.h"




/// <remarks>
/// Для этой процедуры желательна компактность
/// </remarks>
extern "C"
__declspec(dllexport)
Framework::LRESULT
CALLBACK
Keyboard_Procedure(_In_ int code, _In_ Framework::WPARAM wParam, _In_ Framework::LPARAM lParam)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx
	if (code < 0)
	{
		return Framework::CallNextHookEx(NULL, code, wParam, lParam);
	}




	/// <summary>
	/// wParam - The virtual-key code of the key that generated the keystroke message
	/// </summary>
	#define Код_Клавиши (wParam)




	/// <summary>
	/// Нажатие клавиши - макрос формирует ненулевое значение.
	/// Отпускание клавиши - макрос формирует нулевое значение.
	/// </summary>
	/// 
	/// <remarks>
	/// lParam - The repeat count, scan code, extended-key flag, context code,
	///          previous key-state flag, and transition-state flag.
	/// 
	/// Bit 31 - The transition state.
	/// The value is 0 if the key is being pressed and 1 if it is being released.
	/// </remarks>
	#define Клавиша_Нажимается (!((lParam) & 0x80000000))




	/// <summary>
	/// Текущая Раскладка в списке
	/// </summary>
	Раскладки::Раскладка * Текущая_Раскладка = Раскладки::Раскладки;




	// Пока не достигнут конец списка
	while (Текущая_Раскладка != null)
	{
		if (Код_Клавиши == Текущая_Раскладка->Клавиша)
		{
			if (Клавиша_Нажимается)
			{
				Framework::HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Текущая_Раскладка->Описатель, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка == null)
				{
					error_last();

					error_uint64(L"Keyboard_Procedure() - ошибка в ActivateKeyboardLayout(). Описатель = ", (uint64)Текущая_Раскладка->Описатель);

					// Исключаем обработку нажатия этой клавиши
					// другими хуками и оконными процедурами
					return TRUE;
				}




				Framework::DWORD Id_Текущего_Потока = Framework::GetCurrentThreadId();

				Окно_EasyType::Отправить_Сообщение(WM_ИЗМЕНИЛАСЬ_РАСКЛАДКА_КЛАВИАТУРЫ, (Framework::WPARAM)Id_Текущего_Потока, 0);
			}




			// Исключаем обработку нажатия этой клавиши
			// другими хуками и оконными процедурами
			return TRUE;
		}




		// Переходим к следующей Раскладке в списке
		Текущая_Раскладка = Текущая_Раскладка->Следующая;
	}




	return Framework::CallNextHookEx(NULL, code, wParam, lParam);
}
