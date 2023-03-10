#include "framework.h"

#include "..\Коммуникация\Коммуникация.h"

#include "units\errors.h"

#include "Клавиатура.h"
#include "Окно_EasyType.h"




/// <summary>
/// Раскладка
/// </summary>
struct
Раскладка
{
	/// <summary>
	/// Клавиша, включающая раскладку
	/// </summary>
	const WPARAM Клавиша = 0;




	/// <summary>
	/// Id раскладки.
	/// 
	/// Например, L"00000409".
	/// 
	/// Или null в случае HKL_NEXT.
	/// </summary>
	const wchar_t * Id = null;




	/// <summary>
	/// Описатель загруженной раскладки
	/// </summary>
	HKL Описатель = null;
};




/// <summary>
/// Раскладки
/// </summary>
static
Раскладка
Раскладки[] =
{
	/// <summary>
	/// Украинская (расширенная)
	/// </summary>
	Раскладка
	{
		VK_F6,

		L"00020422",

		null
	},




	/// <summary>
	/// Английский США
	/// </summary>
	Раскладка
	{
		VK_F8,

		L"00000409",

		null
	},




	/// <summary>
	/// Русская
	/// </summary>
	Раскладка
	{
		VK_F9,

		L"00000419",

		null
	},




	/// <summary>
	/// Следующая
	/// </summary>
	Раскладка
	{
		VK_PAUSE,

		null,

		(HKL)HKL_NEXT	// Не равен null
	}
};




/// <remarks>
/// Для этой процедуры желательна компактность
/// </remarks>
extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
Keyboard_Procedure(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
	// If code is less than zero, the hook procedure must return the value returned by CallNextHookEx
	if (code < 0)
	{
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	// wParam - The virtual-key code of the key that generated the keystroke message

	// lParam - The repeat count, scan code, extended-key flag, context code,
	//          previous key-state flag, and transition-state flag




	/// <summary>
	/// Нажатие клавиши - макрос формирует ненулевое значение.
	/// Отпускание клавиши - макрос формирует нулевое значение.
	/// </summary>
	/// 
	/// <remarks>
	/// Bit 31 - The transition state.
	/// The value is 0 if the key is being pressed and 1 if it is being released.
	/// </remarks>
	#define Клавиша_Нажимается(L_Параметр) (!((L_Параметр) & 0x80000000))




	const int Количество_Раскладок = sizeof(Раскладки) / sizeof(Раскладки[0]);

	for (int Индекс = 0; Индекс < Количество_Раскладок; Индекс++)
	{
		// wParam - это код клавиши
		if (wParam == Раскладки[Индекс].Клавиша)
		{
			if (Клавиша_Нажимается(lParam))
			{
				// Если раскладка ещё не загружена - загружаем её
				if (Раскладки[Индекс].Описатель == null)
				{
					Раскладки[Индекс].Описатель = LoadKeyboardLayoutW(Раскладки[Индекс].Id, 0);

					if (Раскладки[Индекс].Описатель == null)
					{
						error_last();

						error(L"Keyboard_Procedure() - ошибка в LoadKeyboardLayoutW(). Id = ", Раскладки[Индекс].Id);

						// Исключаем обработку нажатия этой клавиши
						// другими хуками и оконными процедурами
						return TRUE;
					}
				}




				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки[Индекс].Описатель, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка == null)
				{
					error_last();

					error_uint64(L"Keyboard_Procedure() - ошибка в ActivateKeyboardLayout(). Описатель = ", (uint64)Раскладки[Индекс].Описатель);

					// Исключаем обработку нажатия этой клавиши
					// другими хуками и оконными процедурами
					return TRUE;
				}




				DWORD Id_Текущего_Потока = GetCurrentThreadId();

				Окно_EasyType::Отправить_Сообщение(WM_ИЗМЕНИЛАСЬ_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
			}




			// Исключаем обработку нажатия этой клавиши
			// другими хуками и оконными процедурами
			return TRUE;
		}
	}




	return CallNextHookEx(NULL, code, wParam, lParam);
}
