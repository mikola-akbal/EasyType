#include "framework.h"

#include "..\common\generic.h"

HKL KeyboardLayoutEnglishUS = null;
HKL KeyboardLayoutRussianRU = null;
HKL KeyboardLayoutUkrainianUA = null;

proc KeyboardLayoutSwitcherInitialize() {
	KeyboardLayoutEnglishUS   = LoadKeyboardLayoutW(L"00000409", 0);
	KeyboardLayoutRussianRU   = LoadKeyboardLayoutW(L"00000419", 0);
	KeyboardLayoutUkrainianUA = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */
}

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
KeyboardLayoutSwitcher(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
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
			if (!(lParam & 0x80000000)) {
				ActivateKeyboardLayout((HKL)HKL_NEXT, 0);
			}

			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}

		case VK_F10:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000)) {
				ActivateKeyboardLayout(KeyboardLayoutEnglishUS, 0);
			}

			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}

		case VK_F11:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000)) {
				ActivateKeyboardLayout(KeyboardLayoutRussianRU, 0);
			}

			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}

		case VK_F12:
		{
			/* Bit 31 - The transition state
			 * The value is 0 if the key is being pressed and 1 if it is being released
			*/
			if (!(lParam & 0x80000000)) {
				ActivateKeyboardLayout(KeyboardLayoutUkrainianUA, 0);
			}

			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
