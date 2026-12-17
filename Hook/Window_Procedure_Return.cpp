namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Журнал.h"




#include "Сообщение_Изменилась_Раскладка_Клавиатуры.h"




static
proc
Получено_Сообщение_WM_INPUTLANGCHANGE()
{
	try
	{
		Сообщение_Изменилась_Раскладка_Клавиатуры::Отправить();
	}
	catch (readonly Исключение & Исключение)
	{
		Журнал::Запись_Исключение(&Исключение);

		// Съедаем исключение
	}
	catch (...)
	{
		Журнал::Запись(L"Исключение ...");

		Журнал::Запись(L"Файл = ", __FILEW__);

		Журнал::Запись(L"Номер строки = ", __LINE__);

		// Съедаем исключение
	}
}




/// <remarks>
/// Эта функция должна быть компактной и абсолютно надёжной
/// </remarks>
extern "C"
__declspec(dllexport)
Фреймворк::LRESULT
CALLBACK
Window_Procedure_Return(_In_ int code, _In_ Фреймворк::WPARAM wParam, _In_ Фреймворк::LPARAM lParam)
{
	if (code < 0)
	{
		return
		Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
	}




	if (code == HC_ACTION)
	{
		if (lParam)
		{
			Фреймворк::CWPRETSTRUCT *
			Структура =
			(Фреймворк::CWPRETSTRUCT *)lParam;

			if (Структура->message == WM_INPUTLANGCHANGE)
			{
				Получено_Сообщение_WM_INPUTLANGCHANGE();
			}
		}
	}




	return
	Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
}
