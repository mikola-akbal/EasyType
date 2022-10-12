#include "framework.h"

#include "units\errors.h"

#include "..\Communication\Communication.h"




static bool Send_Message_To_EasyType_Window(UINT Message) {
	HWND EasyTypeWindow = FindWindowW(Easy_Type_Window_Class_Name, null);
	if (!EasyTypeWindow) {
		error_last();
		error(L"Send_Message_To_EasyType_Window() - не найдено окно с классом \"", Easy_Type_Window_Class_Name, L"\"");
		return false;
	}

	SendMessageW(EasyTypeWindow, Message, 0, 0);

	return true;
}




extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Window_Procedure_Return(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (code == HC_ACTION) {
		if (lParam) {
			CWPRETSTRUCT * Structure = (CWPRETSTRUCT *)lParam;

			switch (Structure->message) {
				case WM_INPUTLANGCHANGE:
				{
					Send_Message_To_EasyType_Window(WM_EASY_TYPE_INPUT_LANGUAGE_CHANGE);
					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
