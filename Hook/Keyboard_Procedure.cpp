#include "framework.h"

#include "..\Коммуникация\Коммуникация.h"

#include "Клавиатура.h"
#include "Окно_EasyType.h"




/// <remarks>
/// Для этой процедуры желательна компактность,
/// потому что исполняться она будет перед каждым вызовом GetMessage() во всех потоках
/// </remarks>
extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Keyboard_Procedure(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx
	if (code < 0)
	{
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	// wParam - The virtual-key code of the key that generated the keystroke message

	// lParam - The repeat count, scan code, extended-key flag, context code, previous key-state flag, and transition-state flag




	/// <summary>
	/// Нажатие клавиши - макрос формирует ненулевое значение.
	/// Отпускание клавиши - макрос формирует нулевое значение.
	/// </summary>
	/// 
	/// <remarks>
	/// Bit 31 - The transition state.
	/// The value is 0 if the key is being pressed and 1 if it is being released.
	/// </remarks>
	#define Клавиша_Нажимается(L_Параметр) (!((L_Параметр) & 0x80000000))




	switch (wParam)
	{
		case VK_PAUSE:
		{
			if (Клавиша_Нажимается(lParam))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout((HKL)HKL_NEXT, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F8:
		{
			if (Клавиша_Нажимается(lParam))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.English_US, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F9:
		{
			if (Клавиша_Нажимается(lParam))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Russian_RU, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F6:
		{
			if (Клавиша_Нажимается(lParam))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Ukrainian_UA, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}
	}




	return CallNextHookEx(NULL, code, wParam, lParam);
}
