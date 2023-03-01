#include "framework.h"

#include "units\errors.h"

#include "..\Коммуникация\Коммуникация.h"




static bool Отправить_Сообщение_Окну_EasyType(UINT Message) {
	HWND Окно_EasyType = FindWindowW(Easy_Type_Имя_Оконного_Класса, null);

	if (!Окно_EasyType) {
		error_last();

		error(L"Отправить_Сообщение_Окну_EasyType() - не найдено окно с классом \"", Easy_Type_Имя_Оконного_Класса, L"\"");

		return false;
	}




	SendNotifyMessageA(
		Окно_EasyType,	// [in] HWND   hWnd,
		Message,		// [in] UINT   Msg,
		0,				// [in] WPARAM wParam,
		0				// [in] LPARAM lParam
	);

	return true;
}




extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Window_Procedure_Return(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0)
	{
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	if (code == HC_ACTION)
	{
		if (lParam)
		{
			CWPRETSTRUCT * Структура = (CWPRETSTRUCT *)lParam;

			if (Структура->message == WM_INPUTLANGCHANGE)
			{
				Отправить_Сообщение_Окну_EasyType(WM_EASY_TYPE_INPUT_LANGUAGE_CHANGE);
			}
		}
	}




	return CallNextHookEx(NULL, code, wParam, lParam);
}
