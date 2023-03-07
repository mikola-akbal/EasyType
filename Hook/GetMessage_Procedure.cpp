#include "framework.h"

#include "units\errors.h"

#include "..\Коммуникация\Коммуникация.h"

#include "Клавиатура.h"
#include "Окно_EasyType.h"




/// <remarks>
/// Сообщение != null
/// </remarks>
static
proc
Обработать_Сообщение(MSG * Сообщение)
{
	if (Сообщение->message == WM_KEYDOWN)
	{
		// wParam - The virtual-key code of the nonsystem key.

		// lParam - The repeat count, scan code, extended-key flag, context code,
		// previous key-state flag, and transition-state flag, as shown following.
		// Bit 31 - The transition state. The value is always 0 for a WM_KEYDOWN message.




		switch (Сообщение->wParam) // Клавиша
		{
			case VK_PAUSE:
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout((HKL)HKL_NEXT, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка != 0)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}




				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F8:
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.English_US, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка != 0)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}




				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F9:
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Russian_RU, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка != 0)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}




				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F6:
			{
				HKL Предыдущая_Раскладка = ActivateKeyboardLayout(Раскладки_Клавиатур.Ukrainian_UA, 0);

				/* The return value is of type HKL.
				 * If the function succeeds, the return value is the previous input locale identifier.
				 * Otherwise, it is zero.
				*/

				if (Предыдущая_Раскладка != 0)
				{
					DWORD Id_Текущего_Потока = GetCurrentThreadId();

					Окно_EasyType::Отправить_Сообщение(WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ, (WPARAM)Id_Текущего_Потока, 0);
				}




				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}
		}
	}
	else if (Сообщение->message == WM_KEYUP)
	{
		// wParam - The virtual-key code of the nonsystem key.

		// lParam - The repeat count, scan code, extended-key flag, context code,
		// previous key-state flag, and transition-state flag, as shown following.
		// Bit 31 - The transition state. The value is always 1 for a WM_KEYUP message.




		switch (Сообщение->wParam) // Клавиша
		{
			case VK_PAUSE:
			{
				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F8:
			{
				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F9:
			{
				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}




			case VK_F6:
			{
				// Исключаем последующую обработку этого сообщения
				Сообщение->message = WM_NULL;

				return;
			}
		}
	}
}




/// <remarks>
/// WH_KEYBOARD имеет проблемы с одновременной работой 32-битного и 64-битного хука,
/// поэтому от WH_KEYBOARD пришлось отказаться.
/// 
/// У WH_GETMESSAGE этой проблемы нет.
/// </remarks>
extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
GetMessage_Procedure(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
	// If code is less than zero, the hook procedure must pass the message to the CallNextHookEx function
	// without further processing and should return the value returned by CallNextHookEx
	if (code < 0)
	{
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	// wParam - Specifies whether the message has been removed from the queue.
	//          This parameter can be one of the following values.
	//          PM_NOREMOVE, PM_REMOVE.

	// lParam - A pointer to an MSG structure that contains details about the message.

	MSG * Сообщение = (MSG *)lParam;




	// Случаи, когда указатель равен null, в документации не указаны
	// Но, на всякий случай, проверяем
	if (Сообщение == null)
	{
		return CallNextHookEx(NULL, code, wParam, lParam);
	}




	Обработать_Сообщение(Сообщение);




	return CallNextHookEx(NULL, code, wParam, lParam);
}
