#include "framework.h"

#include "Dll_С_Перехватчиками.h"

#include "units\errors.h"




/// <summary>
/// Перехватчик GetMessage()
/// </summary>
namespace Перехватчик_GetMessage
{
	static HHOOK Описатель = null;




	static bool Установить()
	{
		if (Описатель != null)
		{
			return true;
		}




		Описатель = SetWindowsHookExW(WH_GETMESSAGE, Dll_С_Перехватчиками::GetMessage_Procedure, Dll_С_Перехватчиками::Описатель, 0);

		if (Описатель == null)
		{
			error_last();

			error(L"Перехватчик_GetMessage::Установить() - error in SetWindowsHookExW(WH_GETMESSAGE, Dll_С_Перехватчиками::GetMessage_Procedure, Dll_С_Перехватчиками::Описатель, 0)");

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

			error(L"Перехватчик_GetMessage::Убрать() - error in UnhookWindowsHookEx(Описатель)");

			return false;
		}




		Описатель = null;

		return true;
	}
}




/// <summary>
/// Перехватчик возврата из оконной процедуры
/// </summary>
namespace Перехватчик_Возврата_Из_Оконной_Процедуры
{
	static HHOOK Описатель = null;




	static bool Установить()
	{
		if (Описатель != null)
		{
			return true;
		}




		Описатель = SetWindowsHookExW(WH_CALLWNDPROCRET, Dll_С_Перехватчиками::Window_Procedure_Return, Dll_С_Перехватчиками::Описатель, 0);

		if (Описатель == null)
		{
			error_last();

			error(L"Перехватчик_Возврата_Из_Оконной_Процедуры::Установить() - error in SetWindowsHookExW(WH_CALLWNDPROCRET, Dll_С_Перехватчиками::Window_Procedure_Return, Dll_С_Перехватчиками::Описатель, 0)");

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

			error(L"Перехватчик_Возврата_Из_Оконной_Процедуры::Убрать() - error in UnhookWindowsHookEx(Описатель)");

			return false;
		}




		Описатель = null;

		return true;
	}
}




namespace Перехватчики
{
	bool Установить()
	{
		bool Результат = true;




		if (Перехватчик_GetMessage::Установить() == false)
		{
			Результат = false;
		}

		if (Перехватчик_Возврата_Из_Оконной_Процедуры::Установить() == false)
		{
			Результат = false;
		}




		return Результат;
	}




	bool Убрать()
	{
		bool Результат = true;




		if (Перехватчик_GetMessage::Убрать() == false)
		{
			Результат = false;
		}

		if (Перехватчик_Возврата_Из_Оконной_Процедуры::Убрать() == false)
		{
			Результат = false;
		}




		return Результат;
	}
}
