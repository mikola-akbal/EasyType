#include "framework.h"

#include "Caret.h"

#include "..\..\M.low.level\units\errors\errors.h"

#include "..\communication\communication.h"

static bool SendMessageToEasyTypeWindow(UINT Message) {
	HWND EasyTypeWindow = FindWindowW(EasyTypeWindowClassName, null);
	if (!EasyTypeWindow) {
		error_last();
		error(L"SendMessageToEasyTypeWindow() - не найдено окно с классом \"", EasyTypeWindowClassName, L"\"");
		return false;
	}

	SendMessageW(EasyTypeWindow, Message, 0, 0);

	return true;
}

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
					SendMessageToEasyTypeWindow(WM_EASY_TYPE_INPUT_LANGUAGE_CHANGE);
					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
