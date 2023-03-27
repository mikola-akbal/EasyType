#include "framework.h"

#include "units\errors.h"

#include "..\Коммуникация\Коммуникация.h"

#include "Окно_EasyType.h"




extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Window_Procedure_Return(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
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
				DWORD Id_Текущего_Потока = GetCurrentThreadId();

				Окно_EasyType::Отправить_Сообщение(WM_ИЗМЕНИЛАСЬ_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
			}
		}
	}




	return CallNextHookEx(NULL, code, wParam, lParam);
}
