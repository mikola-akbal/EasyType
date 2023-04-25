namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Dll_С_Хуками.h"
#include "Хуки.h"




/// <summary>
/// Хук клавиатуры
/// </summary>
namespace Хук_Клавиатуры
{
	static
	Framework::HHOOK
	Описатель = null;




	static
	proc
	Установить()
	{
		if (Описатель != null)
		{
			return;
		}




		Описатель = Framework::SetWindowsHookExW(WH_KEYBOARD, Dll_С_Хуками::Keyboard_Procedure, Dll_С_Хуками::Описатель, 0);

		if (Описатель == null)
		{
			Хуки::Исключение_Хука Исключение_Хука;

			Исключение_Хука.Сообщение = L"Ошибка в SetWindowsHookExW()";

			Исключение_Хука.GetLastError = Framework::GetLastError();

			Исключение_Хука.Параметры_Uint64[0] = WH_KEYBOARD;

			Исключение_Хука.Параметры_Указатели[0] = Dll_С_Хуками::Keyboard_Procedure;

			Исключение_Хука.Параметры_Указатели[0] = Dll_С_Хуками::Описатель;

			Исключение_Хука.Файл = __FILEW__;

			Исключение_Хука.Номер_Строки = __LINE__;

			throw Исключение_Хука;
		}
	}




	static
	proc
	Убрать()
	{
		if (Описатель == null)
		{
			return;
		}




		Framework::BOOL Результат = Framework::UnhookWindowsHookEx(Описатель);

		if (!Результат)
		{
			Хуки::Исключение_Хука Исключение_Хука;

			Исключение_Хука.Сообщение = L"Ошибка в UnhookWindowsHookEx()";

			Исключение_Хука.GetLastError = Framework::GetLastError();

			Исключение_Хука.Параметры_Указатели[0] = Описатель;

			Исключение_Хука.Файл = __FILEW__;

			Исключение_Хука.Номер_Строки = __LINE__;

			throw Исключение_Хука;
		}




		Описатель = null;
	}
}




/// <summary>
/// Хук возврата из оконной процедуры
/// </summary>
namespace Хук_Возврата_Из_Оконной_Процедуры
{
	static
	Framework::HHOOK
	Описатель = null;




	static
	proc
	Установить()
	{
		if (Описатель != null)
		{
			return;
		}




		Описатель = Framework::SetWindowsHookExW(WH_CALLWNDPROCRET, Dll_С_Хуками::Window_Procedure_Return, Dll_С_Хуками::Описатель, 0);

		if (Описатель == null)
		{
			Хуки::Исключение_Хука Исключение_Хука;

			Исключение_Хука.Сообщение = L"Ошибка в SetWindowsHookExW()";

			Исключение_Хука.GetLastError = Framework::GetLastError();

			Исключение_Хука.Параметры_Uint64[0] = WH_CALLWNDPROCRET;

			Исключение_Хука.Параметры_Указатели[0] = Dll_С_Хуками::Window_Procedure_Return;

			Исключение_Хука.Параметры_Указатели[0] = Dll_С_Хуками::Описатель;

			Исключение_Хука.Файл = __FILEW__;

			Исключение_Хука.Номер_Строки = __LINE__;

			throw Исключение_Хука;
		}
	}




	static
	proc
	Убрать()
	{
		if (Описатель == null)
		{
			return;
		}




		Framework::BOOL Результат = Framework::UnhookWindowsHookEx(Описатель);

		if (!Результат)
		{
			Хуки::Исключение_Хука Исключение_Хука;

			Исключение_Хука.Сообщение = L"Ошибка в UnhookWindowsHookEx()";

			Исключение_Хука.GetLastError = Framework::GetLastError();

			Исключение_Хука.Параметры_Указатели[0] = Описатель;

			Исключение_Хука.Файл = __FILEW__;

			Исключение_Хука.Номер_Строки = __LINE__;

			throw Исключение_Хука;
		}




		Описатель = null;
	}
}




namespace Хуки
{
	proc
	Установить()
	{
		Хук_Клавиатуры::Установить();

		Хук_Возврата_Из_Оконной_Процедуры::Установить();
	}




	proc
	Убрать()
	{
		Хук_Клавиатуры::Убрать();

		Хук_Возврата_Из_Оконной_Процедуры::Убрать();
	}
}
