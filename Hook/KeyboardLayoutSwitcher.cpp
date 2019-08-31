#include "framework.h"

#include "..\common\generic.h"

static HKL EnglishUSHandle = null;
static HKL RussianRUHandle = null;
static HKL UkrainianUAHandle = null;

proc KeyboardLayoutSwitcherInitialize() {
	EnglishUSHandle   = LoadKeyboardLayoutW(L"00000409", 0);
	RussianRUHandle   = LoadKeyboardLayoutW(L"00000419", 0);
	UkrainianUAHandle = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */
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
				ActivateKeyboardLayout(EnglishUSHandle, 0);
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
				ActivateKeyboardLayout(RussianRUHandle, 0);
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
				ActivateKeyboardLayout(UkrainianUAHandle, 0);
			}

			/* Исключаем обработку нажатия этой кнопки
			 * другими хуками и оконными процедурами
			*/
			return TRUE;
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
