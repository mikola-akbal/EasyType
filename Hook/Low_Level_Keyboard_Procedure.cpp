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




/// <summary>
/// Возвращает описатель окна переднего плана.
/// Может быть равен null - например, когда окно теряет активность.
/// </summary>
/// <returns></returns>
static
Фреймворк::HWND
Найти_Окно_Переднего_Плана()
{
	readonly
	Фреймворк::HWND
	Окно_Переднего_Плана =
	Фреймворк::GetForegroundWindow();




	return
	Окно_Переднего_Плана;
}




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




		readonly
		Фреймворк::HWND
		Окно_Переднего_Плана =
		Найти_Окно_Переднего_Плана();




		if (Окно_Переднего_Плана != null)
		{
			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::PostMessageW
			(
				Окно_Переднего_Плана,							// [in, optional] HWND   hWnd
				WM_INPUTLANGCHANGEREQUEST,						// [in]           UINT   Msg
				(Фреймворк::WPARAM)0,							// [in]           WPARAM wParam
				(Фреймворк::LPARAM)Раскладка->Описатель			// [in]           LPARAM lParam
			);




			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в PostMessageW()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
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
				// Чтобы гарантировать корректное исполнение
				if (KBDLLHOOKSTRUCT->vkCode <= Максимальное_Значение_Uint8)
				{
					// Читаем список раскладок из файла Layouts в перехватчике клавиатурного ввода по той причине,
					// что прочитать его в DllMain мы не можем из-за ограничений на вызов функций из User32.dll внутри DllMain

					Загрузить_Раскладки_Если_Они_Ещё_Не_Загружены();




					bool
					Клавиша_Нажимается;




					if((Оконное_Сообщение == WM_KEYDOWN) ||
					   (Оконное_Сообщение == WM_SYSKEYDOWN))
					{
						Клавиша_Нажимается =
						true;
					}
					else if((Оконное_Сообщение == WM_KEYUP) ||
							(Оконное_Сообщение == WM_SYSKEYUP))
					{
						Клавиша_Нажимается =
						false;
					}
					else
					{
						return
						Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
					}




					readonly
					uint8
					Код_Клавиши =
					(uint8)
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
							if (Клавиша_Нажимается)
							{
								Включить_Раскладку(Раскладка);
							}




							// Отправляем нажатие этой клавиши дальше по цепочке хуков,
							// чтобы нажатие этой клавиши попало в высокоуровневый хук клавиатуры
						}
					}
				}
			}
		}
	}




	return
	Фреймворк::CallNextHookEx(NULL, code, wParam, lParam);
}
