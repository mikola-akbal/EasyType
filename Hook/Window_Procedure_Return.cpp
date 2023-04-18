namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Units\errors.h"

#include "..\Коммуникация\Коммуникация.h"

#include ".\Окно_EasyType.h"




extern "C"
__declspec(dllexport)
Framework::LRESULT
CALLBACK
Window_Procedure_Return(_In_ int code, _In_ Framework::WPARAM wParam, _In_ Framework::LPARAM lParam)
{
	if (code < 0)
	{
		return Framework::CallNextHookEx(NULL, code, wParam, lParam);
	}




	if (code == HC_ACTION)
	{
		if (lParam)
		{
			Framework::CWPRETSTRUCT * Структура = (Framework::CWPRETSTRUCT *)lParam;

			if (Структура->message == WM_INPUTLANGCHANGE)
			{
				Framework::DWORD Id_Текущего_Потока = Framework::GetCurrentThreadId();

				Окно_EasyType::Отправить_Сообщение(WM_ИЗМЕНИЛАСЬ_РАСКЛАДКА_КЛАВИАТУРЫ, (Framework::WPARAM)Id_Текущего_Потока, 0);
			}
		}
	}




	return Framework::CallNextHookEx(NULL, code, wParam, lParam);
}
