namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Журнал.h"
#include "Units\Поток.h"




#include "..\Коммуникация\Коммуникация.h"

#include "Окно_EasyType.h"




static
proc
Получено_Сообщение_WM_INPUTLANGCHANGE()
{
	try
	{
		readonly uint32 Id_Текущего_Потока = Поток::Id_Текущего();

		Окно_EasyType::Отправить_Сообщение
		(
			WM_Изменилась_Раскладка_Клавиатуры,
			(Framework::WPARAM)Id_Текущего_Потока,
			0
		);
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
				Получено_Сообщение_WM_INPUTLANGCHANGE();
			}
		}
	}




	return Framework::CallNextHookEx(NULL, code, wParam, lParam);
}
