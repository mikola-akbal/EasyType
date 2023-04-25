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
		Framework::HKL
		Предыдущая_Раскладка =
		Framework::ActivateKeyboardLayout(Раскладка->Описатель, 0);

		/* The return value is of type HKL.
		   If the function succeeds, the return value is the previous input locale identifier.
		   Otherwise, it is zero.
		*/

		if (Предыдущая_Раскладка == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в ActivateKeyboardLayout()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Раскладка->Описатель;

			Исключение.Параметры_Uni_16_Le[0] = Раскладка->Id;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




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
Keyboard_Procedure(_In_ int code, _In_ Framework::WPARAM wParam, _In_ Framework::LPARAM lParam)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx

	if (code < 0)
	{
		return Framework::CallNextHookEx(NULL, code, wParam, lParam);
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




	/// <summary>
	/// Текущая Раскладка в списке
	/// </summary>
	Раскладки::Раскладка * Текущая_Раскладка = Раскладки::Раскладки;




	// Пока не достигнут конец списка
	while (Текущая_Раскладка != null)
	{
		if (Код_Клавиши == Текущая_Раскладка->Клавиша)
		{
			if (Клавиша_Нажимается)
			{
				// Alt зажата - транслитерация из одной раскладки в другую
				// 
				// В процессе транслитерации (между получением и вставкой текста) переключает раскладку
				if (Зажата_Alt)
				{
					Транслитерация_(Текущая_Раскладка);
				}
				// Только активация раскладки
				else
				{
					Активация(Текущая_Раскладка);
				}
			}




			// Исключаем обработку нажатия этой клавиши
			// другими хуками и оконными процедурами

			return TRUE;
		}




		// Переходим к следующей Раскладке в списке

		Текущая_Раскладка = Текущая_Раскладка->Следующая;
	}




	return Framework::CallNextHookEx(NULL, code, wParam, lParam);
}
