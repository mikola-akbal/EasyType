#include "framework.h"

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
CaretColoring(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (code == HC_ACTION) {

	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
