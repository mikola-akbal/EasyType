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




#include "Раскладки.h"




static
proc
Включить_Раскладку(readonly ::Раскладки::Раскладка * readonly Раскладка)
{
	try
	{
		if (Раскладка == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Раскладка == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Фреймворк::HKL
		Предыдущая_Раскладка =
		Фреймворк::ActivateKeyboardLayout(Раскладка->Описатель, 0);

		// The return value is of type HKL.
		// If the function succeeds, the return value is the previous input locale identifier.
		// Otherwise, it is zero.

		if (Предыдущая_Раскладка == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ActivateKeyboardLayout()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Раскладка->Id;

			Исключение.Параметры_Указатели[0] = Раскладка->Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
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
Keyboard_Procedure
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




	// HC_ACTION - 0 - The wParam and lParam parameters contain information about a keystroke message
	if (code == HC_ACTION)
	{
		// Для гарантии корректного исполнения
		// 
		// wParam - The virtual-key code of the key that generated the keystroke message
		if (wParam <= Максимальное_Значение_Uint8)
		{
			// Читаем список раскладок из файла Layouts в перехватчике клавиатурного ввода по той причине,
			// что прочитать его в DllMain мы не можем из-за ограничений на вызов функций из User32.dll внутри DllMain

			Загрузить_Раскладки_Если_Они_Ещё_Не_Загружены();




			/// <summary>
			/// wParam - The virtual-key code of the key that generated the keystroke message
			/// </summary>
			readonly
			uint8
			Код_Клавиши =
			(uint8)
			wParam;




			/// <summary>
			/// Нажатие клавиши - макрос формирует ненулевое значение.
			/// Отпускание клавиши - макрос формирует нулевое значение.
			/// </summary>
			/// 
			/// <remarks>
			/// lParam - The repeat count, scan code, extended-key flag, context code,
			///          previous key-state flag, and transition-state flag.
			/// 
			/// Bit 31 - The transition state.
			/// The value is 0 if the key is being pressed and 1 if it is being released.
			/// </remarks>

			readonly
			bool
			Клавиша_Нажимается =
			(lParam & 0x80000000) == 0x00000000;




			// Проходим по списку раскладок и ищем раскладку, которая включается нажатой клавишей
			for (uint Индекс = 0; Индекс < Раскладки::Количество; Индекс++)
			{
				Раскладки::Раскладка *
				Раскладка =
				&Раскладки::Раскладки[Индекс];




				if (Код_Клавиши == Раскладка->Клавиша)
				{
					if (Клавиша_Нажимается)
					{
						Включить_Раскладку(Раскладка);
					}




					// Исключаем обработку нажатия этой клавиши
					// другими хуками и оконными процедурами

					return
					TRUE;
				}
			}
		}
	}




	return
	Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
}
