#include "framework.h"

#include "..\Коммуникация\Коммуникация.h"

#include "Клавиатура.h"
#include "Сообщения.h"




extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Keyboard_Procedure(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	/* wParam = Virtual Key Code */
	switch (wParam) {
		case VK_PAUSE:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout((HKL)HKL_NEXT, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					HKL Текущая_Раскладка = GetKeyboardLayout(
						0 // [in] DWORD idThread - The identifier of the thread to query, or 0 for the current thread
					);

					if (Текущая_Раскладка)
					{
						Отправить_Сообщение_Окну_EasyType(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Текущая_Раскладка, 0);
					}
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F8:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.English_US, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					Отправить_Сообщение_Окну_EasyType(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Раскладки_Клавиатур.English_US, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F9:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Russian_RU, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					Отправить_Сообщение_Окну_EasyType(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Раскладки_Клавиатур.Russian_RU, 0);
				}
			}




			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}




		case VK_F6:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000))
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Ukrainian_UA, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка)
				{
					Отправить_Сообщение_Окну_EasyType(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Раскладки_Клавиатур.Ukrainian_UA, 0);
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
