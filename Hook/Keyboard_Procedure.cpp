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




#include "Сокет_EasyType.h"
#include "Раскладки.h"
#include "Транслитерация.h"




static
proc
Транслитерация_(readonly ::Раскладки::Раскладка * readonly Целевая_Раскладка)
{
	try
	{
		Транслитерация::Выполнить(Целевая_Раскладка);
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
Активация(readonly ::Раскладки::Раскладка * readonly Раскладка)
{
	try
	{
		Фреймворк::HKL
		Предыдущая_Раскладка =
		Фреймворк::ActivateKeyboardLayout(Раскладка->Описатель, 0);

		/* The return value is of type HKL.
		   If the function succeeds, the return value is the previous input locale identifier.
		   Otherwise, it is zero.
		*/

		if (Предыдущая_Раскладка == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ActivateKeyboardLayout()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Раскладка->Описатель;

			Исключение.Параметры_Uni_16_Le[0] = Раскладка->Id;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Сокет_EasyType::Отправить_Сообщение_Изменилась_Раскладка_Клавиатуры();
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
Keyboard_Procedure(_In_ int code, _In_ Фреймворк::WPARAM wParam, _In_ Фреймворк::LPARAM lParam)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx

	if (code < 0)
	{
		return
		Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
	}




	// Только для случая, когда сообщения WM_KEYUP и WM_KEYDOWN удаляются из очереди сообщений
	if (code == HC_ACTION)
	{
		// Читаем список раскладок из файла Layouts в перехватчике клавиатурного ввода по той причине,
		// что прочитать его в DllMain мы не можем из-за ограничений на вызов функций из User32.dll внутри DllMain.

		if (Раскладки::Количество == 0)
		{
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




		/// <summary>
		/// wParam - The virtual-key code of the key that generated the keystroke message
		/// </summary>
		#define Код_Клавиши (wParam)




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
		#define Клавиша_Нажимается (!((lParam) & 0x80000000))




		/// <summary>
		/// Зажата Alt - макрос формирует ненулевое значение.
		/// Alt не зажата - макрос формирует нулевое значение.
		/// </summary>
		/// 
		/// <remarks>
		/// lParam - The repeat count, scan code, extended-key flag, context code,
		///          previous key-state flag, and transition-state flag.
		/// 
		/// Bit 29 - The context code. The value is 1 if the ALT key is down; otherwise, it is 0.
		/// </remarks>
		#define Зажата_Alt ((lParam) & 0x20000000)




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
					// Alt зажата - транслитерация из одной раскладки в другую
					// 
					// В процессе транслитерации (между получением и вставкой текста) переключает раскладку
					if (Зажата_Alt)
					{
						Транслитерация_(Раскладка);
					}
					// Только активация раскладки
					else
					{
						Активация(Раскладка);
					}
				}




				// Исключаем обработку нажатия этой клавиши
				// другими хуками и оконными процедурами

				return
				TRUE;
			}
		}
	}




	return
	Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
}
