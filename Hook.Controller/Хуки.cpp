#include "framework.h"

#include "Dll_С_Хуками.h"

#include "units\errors.h"




/// <summary>
/// Хук клавиатуры
/// </summary>
namespace Хук_Клавиатуры
{
	static HHOOK Описатель = null;




	static bool Установить()
	{
		if (Описатель != null)
		{
			return true;
		}




		Описатель = SetWindowsHookExW(WH_KEYBOARD, Dll_С_Хуками::Keyboard_Procedure, Dll_С_Хуками::Описатель, 0);

		if (Описатель == null)
		{
			error_last();

			error(L"Хук_Клавиатуры::Установить() - error in SetWindowsHookExW(WH_KEYBOARD, Dll_С_Хуками::Keyboard_Procedure, Dll_С_Хуками::Описатель, 0)");

			return false;
		}




		return true;
	}




	static bool Убрать()
	{
		if (Описатель == null)
		{
			return true;
		}




		if (!UnhookWindowsHookEx(Описатель))
		{
			error_last();

			error(L"Хук_Клавиатуры::Убрать() - error in UnhookWindowsHookEx(Описатель)");

			return false;
		}




		Описатель = null;

		return true;
	}
}




/// <summary>
/// Хук возврата из оконной процедуры
/// </summary>
namespace Хук_Возврата_Из_Оконной_Процедуры
{
	static HHOOK Описатель = null;




	static bool Установить()
	{
		if (Описатель != null)
		{
			return true;
		}




		Описатель = SetWindowsHookExW(WH_CALLWNDPROCRET, Dll_С_Хуками::Window_Procedure_Return, Dll_С_Хуками::Описатель, 0);

		if (Описатель == null)
		{
			error_last();

			error(L"Хук_Возврата_Из_Оконной_Процедуры::Установить() - error in SetWindowsHookExW(WH_CALLWNDPROCRET, Dll_С_Хуками::Window_Procedure_Return, Dll_С_Хуками::Описатель, 0)");

			return false;
		}




		return true;
	}




	static bool Убрать()
	{
		if (Описатель == null)
		{
			return true;
		}




		if (!UnhookWindowsHookEx(Описатель))
		{
			error_last();

			error(L"Хук_Возврата_Из_Оконной_Процедуры::Убрать() - error in UnhookWindowsHookEx(Описатель)");

			return false;
		}




		Описатель = null;

		return true;
	}
}




namespace Хуки
{
	bool Установить()
	{
		bool Результат = true;




		if (Хук_Клавиатуры::Установить() == false)
		{
			Результат = false;
		}

		if (Хук_Возврата_Из_Оконной_Процедуры::Установить() == false)
		{
			Результат = false;
		}




		return Результат;
	}




	bool Убрать()
	{
		bool Результат = true;




		if (Хук_Клавиатуры::Убрать() == false)
		{
			Результат = false;
		}

		if (Хук_Возврата_Из_Оконной_Процедуры::Убрать() == false)
		{
			Результат = false;
		}




		return Результат;
	}
}
