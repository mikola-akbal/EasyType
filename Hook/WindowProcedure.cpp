#include "framework.h"

#include "Caret.h"

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
WindowProcedure(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (code == HC_ACTION) {
		if (lParam) {
			CWPSTRUCT * Structure = (CWPSTRUCT *)lParam;

			switch (Structure->message) {
				case WM_KILLFOCUS:
				{
					DestroyCaret();
					break;
				}

				case WM_COMMAND:
				{
					/* HIWORD(wParam):
					 * 0 - Menu
					 * 1 - Accelerator
					 * Control-defined notification code - Notification from child window
					*/
					switch (HIWORD(Structure->wParam)) {
						case EN_SETFOCUS:
						case EN_UPDATE:
						{
							/* lParam - Handle to the control window
							*/
							CaretSet((HWND)Structure->lParam);
							break;
						}
					}

					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
