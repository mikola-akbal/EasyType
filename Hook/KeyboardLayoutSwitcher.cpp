#include "framework.h"

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
KeyboardLayoutSwitcher(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (wParam == VK_PAUSE) {
		/* Bit 31 - The transition state
			* The value is 0 if the key is being pressed and 1 if it is being released
		*/
		if (!(lParam & 0x80000000)) {
			ActivateKeyboardLayout((HKL)HKL_NEXT, 0);
			return TRUE;
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
