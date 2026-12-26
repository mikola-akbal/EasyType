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
#include "Libraries\Клавиша.h"




#include "Раскладки.h"




static
proc
Загрузить_Раскладки_Если_Они_Ещё_Не_Загружены()
{
	// Если раскладки уже загружены - ничего не делаем
	if (Раскладки::Количество > 0)
	{
		return;
	}




	// В случае исключения при загрузке раскладок ничего не делаем.
	// Раскладки, которые успели загрузится в список раскладок, - корректны.

	try
	{
		Раскладки::Загрузить();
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
Low_Level_Keyboard_Procedure
(
	_In_ int code,
	_In_ Фреймворк::WPARAM wParam,
	_In_ Фреймворк::LPARAM lParam
)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx

	if (code < 0)
	{
		return
		Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
	}




	// HC_ACTION == 0 - The wParam and lParam parameters contain information about a keyboard message
	if (code == HC_ACTION)
	{
		/// <summary>
		/// wParam.
		/// The identifier of the keyboard message.
		/// This parameter can be one of the following messages: WM_KEYDOWN, WM_KEYUP, WM_SYSKEYDOWN, or WM_SYSKEYUP.
		/// </summary>
		readonly
		uint16
		Оконное_Сообщение =
		(uint16)
		wParam;




		// Чтобы гарантировать корректное исполнение
		if((Оконное_Сообщение == WM_KEYDOWN)    ||
		   (Оконное_Сообщение == WM_KEYUP)      ||
		   (Оконное_Сообщение == WM_SYSKEYDOWN) ||
		   (Оконное_Сообщение == WM_SYSKEYUP))
		{
			/// <summary>
			/// lParam.
			/// A pointer to a KBDLLHOOKSTRUCT structure.
			/// </summary>
			readonly
			Фреймворк::KBDLLHOOKSTRUCT *
			readonly
			KBDLLHOOKSTRUCT =
			(Фреймворк::KBDLLHOOKSTRUCT *)
			lParam;




			// Чтобы гарантировать корректное исполнение
			if (KBDLLHOOKSTRUCT != null)
			{
				// Читаем список раскладок из файла Layouts в перехватчике клавиатурного ввода по той причине,
				// что прочитать его в DllMain мы не можем из-за ограничений на вызов функций из User32.dll внутри DllMain

				Загрузить_Раскладки_Если_Они_Ещё_Не_Загружены();




				Код_Клавиши =
				KBDLLHOOKSTRUCT->vkCode;




				// Проходим по списку раскладок и ищем раскладку, которая включается нажатой клавишей
				for (uint Индекс = 0; Индекс < Раскладки::Количество; Индекс++)
				{
					readonly
					Раскладки::Раскладка *
					readonly
					Раскладка =
					&Раскладки::Раскладки[Индекс];




					if (Код_Клавиши == Раскладка->Клавиша)
					{

					}
				}
			}
		}
	}




	return
	Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
}
