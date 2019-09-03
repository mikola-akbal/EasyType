#include "framework.h"

#include "Caret.h"

#include "..\units\errors\errors.h"

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
WindowProcedureReturn(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (code == HC_ACTION) {
		if (lParam) {
			CWPRETSTRUCT * Structure = (CWPRETSTRUCT *)lParam;

			switch (Structure->message) {
				case WM_INPUTLANGCHANGE:
				{
					CaretSet(Structure->hwnd);
					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
