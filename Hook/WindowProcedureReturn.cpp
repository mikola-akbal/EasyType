#include "framework.h"

#include "units\errors.h"

#include "..\Communication.2\Communication.2.h"

static bool SendMessageToEasyTypeWindow(UINT Message) {
	HWND EasyTypeWindow = FindWindowW(Easy_Type_Window_Class_Name, null);
	if (!EasyTypeWindow) {
		error_last();
		error(L"SendMessageToEasyTypeWindow() - не найдено окно с классом \"", Easy_Type_Window_Class_Name, L"\"");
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
					SendMessageToEasyTypeWindow(WM_EASY_TYPE_INPUT_LANGUAGE_CHANGE);
					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
