#define _CRT_SECURE_NO_WARNINGS




namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Commctrl_H

		#define Commctrl_H

		#include <commctrl.h>

	#endif




	#ifndef Stdio_H

		#define Stdio_H

		#include <stdio.h>

	#endif
}




#include "Generic.h"
#include "Строка.h"
#include "Окно.h"
#include "Журнал.h"




namespace Окно
{
	static
	bool
	Инициализировано = false;




	static
	Framework::HFONT
	Стандартный_Шрифт = null;




	#pragma comment(lib, "comctl32.lib")




	static
	proc
	Инициализировать_Если_Это_Ещё_Не_Сделано()
	{
		if (Инициализировано == true)
		{
			return;
		}




		Framework::INITCOMMONCONTROLSEX Init_Common_Controls_Ex;

		Init_Common_Controls_Ex.dwSize = length(Framework::INITCOMMONCONTROLSEX);

		Init_Common_Controls_Ex.dwICC = ICC_PROGRESS_CLASS;




		readonly
		Framework::BOOL
		Результат =
		Framework::InitCommonControlsEx(&Init_Common_Controls_Ex);

		if (!Результат)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в InitCommonControlsEx()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Стандартный_Шрифт = Framework::CreateFontW
		(
			0,
			0,
			0,
			0,
			FW_BOLD,
			FALSE,
			FALSE,
			FALSE,
			DEFAULT_CHARSET,
			OUT_DEFAULT_PRECIS,
			CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,
			DEFAULT_PITCH,
			L"Courier New"
		);

		if (Стандартный_Шрифт == null)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в CreateFontW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Инициализировано = true;
	}




	proc
	Установить_Положение(Framework::HWND window, readonly uint32 x, readonly uint32 y)
	{
		if (!Framework::SetWindowPos(window, Framework::HWND(0), x, y, 0, 0, SWP_NOOWNERZORDER | SWP_NOSIZE))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	Установить_Размер(Framework::HWND window, readonly uint32 width, readonly uint32 height)
	{
		if (!Framework::SetWindowPos(window, Framework::HWND(0), 0, 0, width, height, SWP_NOOWNERZORDER | SWP_NOMOVE))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	Установить_Положение_И_Размер(Framework::HWND window, readonly uint32 x, readonly uint32 y, readonly uint32 width, readonly uint32 height)
	{
		if (!Framework::SetWindowPos(window, Framework::HWND(0), x, y, width, height, SWP_NOOWNERZORDER))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	get_screen_rectangle(Framework::RECT * rectangle)
	{
		Framework::HWND screen = Framework::GetDesktopWindow();

		if (screen == null)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetDesktopWindow()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}

		if (!GetWindowRect(screen, rectangle))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetWindowRect()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	get_client_rectangle(readonly Framework::HWND window, Framework::RECT * rectangle)
	{
		if (!GetClientRect(window, rectangle))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetClientRect()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	get_window_rectangle(readonly Framework::HWND window, Framework::RECT * rectangle)
	{
		if (!GetWindowRect(window, rectangle))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetWindowRect()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	Поместить_В_Центре_Экрана(Framework::HWND window)
	{
		Framework::RECT screen_rectangle;

		get_screen_rectangle(&screen_rectangle);




		Framework::RECT window_rectangle;

		get_window_rectangle(window, &window_rectangle);




		uint32 x = (screen_rectangle.right - screen_rectangle.left) / 2 - (window_rectangle.right - window_rectangle.left) / 2;

		uint32 y = (screen_rectangle.bottom - screen_rectangle.top) / 2 - (window_rectangle.bottom - window_rectangle.top) / 2;




		Установить_Положение(window, x, y);
	}




	Framework::HWND
	Создать_Static(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent, readonly uni_16_le * text)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		Framework::HWND result = CreateWindowExW(0, L"STATIC", text, WS_CHILD, 0, 0, 0, 0, parent, nullptr, Описатель_Экземпляра_Приложения, nullptr);

		if (!result)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return result;
	}




	Framework::HWND
	Создать_Button(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent, readonly uni_16_le * text, readonly uint16 id)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		Framework::HWND result = Framework::CreateWindowExW(0, L"BUTTON", text, WS_CHILD | BS_FLAT, 0, 0, 0, 0, parent, (Framework::HMENU)id, Описатель_Экземпляра_Приложения, nullptr);

		if (!result)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return result;
	}




	Framework::HWND
	Создать_Progress(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		Framework::HWND result = CreateWindowExW(0, PROGRESS_CLASS, L"", WS_CHILD, 0, 0, 0, 0, parent, nullptr, Описатель_Экземпляра_Приложения, nullptr);

		if (!result)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return result;
	}




	Framework::HWND
	Создать_Окно(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly uni_16_le * class_name, readonly uni_16_le * text, uint32 style)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		Framework::HWND result = CreateWindowExW
		(
			0,
			class_name,
			text,
			style,
			0,
			0,
			0,
			0,
			nullptr,
			nullptr,
			Описатель_Экземпляра_Приложения,
			nullptr
		);

		if (!result)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return result;
	}




	static
	Framework::BOOL
	CALLBACK
	set_standard_font(Framework::HWND child, Framework::LPARAM lParam)
	{
		if (Стандартный_Шрифт != null)
		{
			Framework::SendMessageW(child, WM_SETFONT, (Framework::WPARAM)Стандартный_Шрифт, TRUE);
		}

		return TRUE;
	}




	proc
	Установить_Стандартный_Шрифт(Framework::HWND window)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		if (!EnumChildWindows(window, set_standard_font, 0))
		{
			// There are no child windows
			if (Framework::GetLastError() == 0)
			{
				return;
			}




			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в EnumChildWindows()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	window_show(Framework::HWND window, int show)
	{
		ShowWindow(window, show);

		if (!UpdateWindow(window))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в UpdateWindow()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	bool
	Закрыть(Framework::HWND window)
	{
		Framework::LRESULT result = Framework::SendMessageW(window, WM_CLOSE, 0, 0);
		if(!result) return true;
		return false;
	}




	bool
	combo_box_clear(Framework::HWND combo_box)
	{
		Framework::SendMessageW(combo_box, CB_RESETCONTENT, 0, 0);
		return true;
	}




	proc
	combo_box_add(Framework::HWND combo_box, readonly uni_16_le * string, readonly uint32 value)
	{
		Framework::LRESULT index = Framework::SendMessageW(combo_box, CB_ADDSTRING, 0, (Framework::LPARAM)string);

		if (index == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_ADDSTRING)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_SETITEMDATA, (Framework::WPARAM)index, (Framework::LPARAM)value);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_SETITEMDATA)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	uint32
	combo_box_count(Framework::HWND combo_box)
	{
		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_GETCOUNT, 0, 0);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_GETCOUNT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return (uint32)result;
	}




	static
	uint32
	combo_box_get_value(Framework::HWND combo_box, readonly uint32 index)
	{
		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_GETITEMDATA, (Framework::WPARAM)index, 0);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_GETITEMDATA)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return (uint32)result;
	}




	bool
	combo_box_get_current_value(Framework::HWND combo_box, uint32 * value)
	{
		int32 index = combo_box_get_current_index(combo_box);

		if (index < 0) return false;




		*value = combo_box_get_value(combo_box, index);

		return true;
	}




	proc
	combo_box_set_current_value(Framework::HWND combo_box, readonly uint32 value)
	{
		uint32 count = combo_box_count(combo_box);

		for (uint32 index = 0; index < count; index++)
		{
			uint32 current_value = combo_box_get_value(combo_box, index);

			if (current_value == value)
			{
				combo_box_set_current_index(combo_box, index);

				break;
			}
		}
	}




	proc
	combo_box_get_current_string(Framework::HWND combo_box, uni_16_le * string, readonly uint string_buffer_length)
	{
		if (string_buffer_length == 0)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"string_buffer_length == 0";

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		string[0] = 0;




		int32 index = combo_box_get_current_index(combo_box);

		if (index < 0) return;




		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_GETLBTEXTLEN, (Framework::WPARAM)index, 0);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXTLEN)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}

		if (string_buffer_length < (uint)(result + 1))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"String buffer is not enough";

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		result = Framework::SendMessageW(combo_box, CB_GETLBTEXT, (Framework::WPARAM)index, (Framework::LPARAM)string);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		string[string_buffer_length - 1] = 0;
	}




	proc
	combo_box_set_current_string(Framework::HWND combo_box, readonly uni_16_le * string)
	{
		Framework::LRESULT index = Framework::SendMessageW(combo_box, CB_FINDSTRINGEXACT, (Framework::WPARAM)(-1), (Framework::LPARAM)string);

		if (index == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_FINDSTRINGEXACT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		combo_box_set_current_index(combo_box, (int32)index);
	}




	int32
	combo_box_get_current_index(Framework::HWND combo_box)
	{
		return (int32)Framework::SendMessageW(combo_box, CB_GETCURSEL, 0, 0);
	}




	proc
	combo_box_set_current_index(Framework::HWND combo_box, readonly int32 index)
	{
		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_SETCURSEL, (Framework::WPARAM)index, 0);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_SETCURSEL)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	combo_box_remove_value(Framework::HWND combo_box, readonly uint32 value)
	{
		uint32 count = combo_box_count(combo_box);

		for (uint32 index = 0; index < count; index++)
		{
			uint32 current_value = combo_box_get_value(combo_box, index);

			if (current_value == value)
			{
				Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_DELETESTRING, (Framework::WPARAM)index, 0);

				if (result == CB_ERR)
				{
					Исключение_Окна Исключение_Окна;

					Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_DELETESTRING)";

					Исключение_Окна.GetLastError = Framework::GetLastError();

					Исключение_Окна.Файл = __FILEW__;

					Исключение_Окна.Номер_Строки = __LINE__;

					throw Исключение_Окна;
				}




				break;
			}
		}
	}




	proc
	list_box_clear(Framework::HWND list_box)
	{
		Framework::SendMessageW(list_box, LB_RESETCONTENT, 0, 0);
	}




	proc
	list_box_add(Framework::HWND list_box, readonly uni_16_le * string, readonly uint32 value)
	{
		Framework::LRESULT index = Framework::SendMessageW(list_box, LB_ADDSTRING, 0, (Framework::LPARAM)string);

		if (index == LB_ERR || index == LB_ERRSPACE)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_ADDSTRING)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_SETITEMDATA, (Framework::WPARAM)index, (Framework::LPARAM)value);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_SETITEMDATA)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	proc
	list_box_remove_index(Framework::HWND list_box, readonly uint32 index)
	{
		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_DELETESTRING, (Framework::WPARAM)index, 0);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_DELETESTRING)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	int32
	list_box_get_current_index(Framework::HWND list_box)
	{
		return (int32)Framework::SendMessageW(list_box, LB_GETCURSEL, 0, 0);
	}




	proc
	list_box_set_current_index(Framework::HWND list_box, readonly int32 index)
	{
		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_SETCURSEL, (Framework::WPARAM)index, 0);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_SETCURSEL)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}




	static
	uint32
	list_box_get_value(Framework::HWND list_box, readonly uint32 index)
	{
		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_GETITEMDATA, (Framework::WPARAM)index, 0);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_GETITEMDATA)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return (uint32)result;
	}




	bool
	list_box_get_current_value(Framework::HWND list_box, uint32 * value)
	{
		int32 index = list_box_get_current_index(list_box);

		if (index < 0) return false;




		*value = list_box_get_value(list_box, index);

		return true;
	}




	bool
	list_box_get_current_string(Framework::HWND list_box, uni_16_le * string, readonly uint string_buffer_length)
	{
		int32 index = list_box_get_current_index(list_box);

		if(index < 0) return false;




		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_GETTEXTLEN, (Framework::WPARAM)index, 0);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXTLEN)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		if (string_buffer_length < (uint)(result + 1))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"String buffer is not enough";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		result = Framework::SendMessageW(list_box, LB_GETTEXT, (Framework::WPARAM)index, (Framework::LPARAM)string);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		string[string_buffer_length - 1] = 0;

		return true;
	}




	uint32
	list_box_count(Framework::HWND list_box)
	{
		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_GETCOUNT, 0, 0);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_GETCOUNT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		return (uint32)result;
	}




	proc
	Получить_Текст(readonly Framework::HWND window, uni_16_le * readonly buffer, readonly uint buffer_length)
	{
		if (buffer_length == 0)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"buffer_length == 0";

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Framework::LRESULT
		Результат =
		Framework::SendMessageW(window, WM_GETTEXT, (Framework::WPARAM)buffer_length, (Framework::LPARAM)buffer);

		if (Результат < 0)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(WM_GETTEXT)";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Параметры_Uint[0] = Результат;

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		buffer[buffer_length - 1] = 0;
	}




	proc
	Установить_Текст(readonly Framework::HWND window, readonly uni_16_le * readonly string)
	{
		Framework::LRESULT result = Framework::SendMessageW(window, WM_SETTEXT, 0, (Framework::LPARAM)string);

		if (result == TRUE)
		{
			return;
		}




		Исключение_Окна Исключение_Окна;

		Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(WM_SETTEXT)";

		Исключение_Окна.GetLastError = Framework::GetLastError();

		Исключение_Окна.Файл = __FILEW__;

		Исключение_Окна.Номер_Строки = __LINE__;

		throw Исключение_Окна;
	}




	proc
	window_enable(Framework::HWND window, readonly bool Состояние)
	{
		EnableWindow(window, Состояние);
	}




	proc
	edit_set_text_limit(Framework::HWND edit, readonly uint32 limit)
	{
		Framework::SendMessageW(edit, EM_SETLIMITTEXT, (Framework::WPARAM)limit, 0);
	}




	proc
	Установить_Текст_Элемента_Диалога(Framework::HWND Описатель_Диалога, int id, readonly uni_16_le * string)
	{
		Framework::BOOL Результат = Framework::SetDlgItemTextW
		(
			Описатель_Диалога,		// [in] HWND   hDlg
			id,						// [in] int    nIDDlgItem
			string					// [in] LPCSTR lpString
		);

		if (!Результат)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SetDlgItemTextW()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}
}




namespace Журнал
{
	static
	readonly
	uni_16_le *
	Мнемоника_Оконного_Сообщения(readonly Framework::UINT Сообщение)
	{
		branch (Сообщение)
		{
			equal WM_NULL: return L"WM_NULL";

			equal WM_CREATE: return L"WM_CREATE";

			equal WM_DESTROY: return L"WM_DESTROY";

			equal WM_MOVE: return L"WM_MOVE";

			equal WM_SIZE: return L"WM_SIZE";

			equal WM_ACTIVATE: return L"WM_ACTIVATE";




			equal WM_SETFOCUS: return L"WM_SETFOCUS";

			equal WM_KILLFOCUS: return L"WM_KILLFOCUS";

			equal WM_ENABLE: return L"WM_ENABLE";

			equal WM_SETREDRAW: return L"WM_SETREDRAW";

			equal WM_SETTEXT: return L"WM_SETTEXT";

			equal WM_GETTEXT: return L"WM_GETTEXT";

			equal WM_GETTEXTLENGTH: return L"WM_GETTEXTLENGTH";

			equal WM_PAINT: return L"WM_PAINT";

			equal WM_CLOSE: return L"WM_CLOSE";




			equal WM_QUERYENDSESSION: return L"WM_QUERYENDSESSION";

			equal WM_QUERYOPEN: return L"WM_QUERYOPEN";

			equal WM_ENDSESSION: return L"WM_ENDSESSION";




			equal WM_QUIT: return L"WM_QUIT";

			equal WM_ERASEBKGND: return L"WM_ERASEBKGND";

			equal WM_SYSCOLORCHANGE: return L"WM_SYSCOLORCHANGE";

			equal WM_SHOWWINDOW: return L"WM_SHOWWINDOW";

			equal WM_WININICHANGE: return L"WM_WININICHANGE";




			equal WM_DEVMODECHANGE: return L"WM_DEVMODECHANGE";




			equal WM_ACTIVATEAPP: return L"WM_ACTIVATEAPP";




			equal WM_FONTCHANGE: return L"WM_FONTCHANGE";

			equal WM_TIMECHANGE: return L"WM_TIMECHANGE";

			equal WM_CANCELMODE: return L"WM_CANCELMODE";

			equal WM_SETCURSOR: return L"WM_SETCURSOR";

			equal WM_MOUSEACTIVATE: return L"WM_MOUSEACTIVATE";

			equal WM_CHILDACTIVATE: return L"WM_CHILDACTIVATE";

			equal WM_QUEUESYNC: return L"WM_QUEUESYNC";

			equal WM_GETMINMAXINFO: return L"WM_GETMINMAXINFO";




			equal WM_PAINTICON: return L"WM_PAINTICON";

			equal WM_ICONERASEBKGND: return L"WM_ICONERASEBKGND";

			equal WM_NEXTDLGCTL: return L"WM_NEXTDLGCTL";

			equal WM_SPOOLERSTATUS: return L"WM_SPOOLERSTATUS";

			equal WM_DRAWITEM: return L"WM_DRAWITEM";

			equal WM_MEASUREITEM: return L"WM_MEASUREITEM";

			equal WM_DELETEITEM: return L"WM_DELETEITEM";

			equal WM_VKEYTOITEM: return L"WM_VKEYTOITEM";

			equal WM_CHARTOITEM: return L"WM_CHARTOITEM";

			equal WM_SETFONT: return L"WM_SETFONT";

			equal WM_GETFONT: return L"WM_GETFONT";

			equal WM_SETHOTKEY: return L"WM_SETHOTKEY";

			equal WM_GETHOTKEY: return L"WM_GETHOTKEY";

			equal WM_QUERYDRAGICON: return L"WM_QUERYDRAGICON";

			equal WM_COMPAREITEM: return L"WM_COMPAREITEM";




			equal WM_GETOBJECT: return L"WM_GETOBJECT";




			equal WM_COMPACTING: return L"WM_COMPACTING";

			equal WM_COMMNOTIFY: return L"WM_COMMNOTIFY";

			equal WM_WINDOWPOSCHANGING: return L"WM_WINDOWPOSCHANGING";

			equal WM_WINDOWPOSCHANGED: return L"WM_WINDOWPOSCHANGED";




			equal WM_POWER: return L"WM_POWER";




			equal WM_COPYDATA: return L"WM_COPYDATA";

			equal WM_CANCELJOURNAL: return L"WM_CANCELJOURNAL";




			equal WM_NOTIFY: return L"WM_NOTIFY";

			equal WM_INPUTLANGCHANGEREQUEST: return L"WM_INPUTLANGCHANGEREQUEST";

			equal WM_INPUTLANGCHANGE: return L"WM_INPUTLANGCHANGE";

			equal WM_TCARD: return L"WM_TCARD";

			equal WM_HELP: return L"WM_HELP";

			equal WM_USERCHANGED: return L"WM_USERCHANGED";

			equal WM_NOTIFYFORMAT: return L"WM_NOTIFYFORMAT";




			equal WM_CONTEXTMENU: return L"WM_CONTEXTMENU";

			equal WM_STYLECHANGING: return L"WM_STYLECHANGING";

			equal WM_STYLECHANGED: return L"WM_STYLECHANGED";

			equal WM_DISPLAYCHANGE: return L"WM_DISPLAYCHANGE";

			equal WM_GETICON: return L"WM_GETICON";

			equal WM_SETICON: return L"WM_SETICON";




			equal WM_NCCREATE: return L"WM_NCCREATE";

			equal WM_NCDESTROY: return L"WM_NCDESTROY";

			equal WM_NCCALCSIZE: return L"WM_NCCALCSIZE";

			equal WM_NCHITTEST: return L"WM_NCHITTEST";

			equal WM_NCPAINT: return L"WM_NCPAINT";

			equal WM_NCACTIVATE: return L"WM_NCACTIVATE";

			equal WM_GETDLGCODE: return L"WM_GETDLGCODE";




			equal WM_SYNCPAINT: return L"WM_SYNCPAINT";




			equal WM_NCMOUSEMOVE: return L"WM_NCMOUSEMOVE";

			equal WM_NCLBUTTONDOWN: return L"WM_NCLBUTTONDOWN";

			equal WM_NCLBUTTONUP: return L"WM_NCLBUTTONUP";

			equal WM_NCLBUTTONDBLCLK: return L"WM_NCLBUTTONDBLCLK";

			equal WM_NCRBUTTONDOWN: return L"WM_NCRBUTTONDOWN";

			equal WM_NCRBUTTONUP: return L"WM_NCRBUTTONUP";

			equal WM_NCRBUTTONDBLCLK: return L"WM_NCRBUTTONDBLCLK";

			equal WM_NCMBUTTONDOWN: return L"WM_NCMBUTTONDOWN";

			equal WM_NCMBUTTONUP: return L"WM_NCMBUTTONUP";

			equal WM_NCMBUTTONDBLCLK: return L"WM_NCMBUTTONDBLCLK";




			equal WM_NCXBUTTONDOWN: return L"WM_NCXBUTTONDOWN";

			equal WM_NCXBUTTONUP: return L"WM_NCXBUTTONUP";

			equal WM_NCXBUTTONDBLCLK: return L"WM_NCXBUTTONDBLCLK";




			equal WM_INPUT_DEVICE_CHANGE: return L"WM_INPUT_DEVICE_CHANGE";




			equal WM_INPUT: return L"WM_INPUT";




			equal WM_KEYDOWN: return L"WM_KEYDOWN";

			equal WM_KEYUP: return L"WM_KEYUP";

			equal WM_CHAR: return L"WM_CHAR";

			equal WM_DEADCHAR: return L"WM_DEADCHAR";

			equal WM_SYSKEYDOWN: return L"WM_SYSKEYDOWN";

			equal WM_SYSKEYUP: return L"WM_SYSKEYUP";

			equal WM_SYSCHAR: return L"WM_SYSCHAR";

			equal WM_SYSDEADCHAR: return L"WM_SYSDEADCHAR";

			equal WM_UNICHAR: return L"WM_UNICHAR";

			equal UNICODE_NOCHAR: return L"UNICODE_NOCHAR";




			equal WM_IME_STARTCOMPOSITION: return L"WM_IME_STARTCOMPOSITION";

			equal WM_IME_ENDCOMPOSITION: return L"WM_IME_ENDCOMPOSITION";




			equal WM_IME_COMPOSITION: return L"WM_IME_COMPOSITION";




			equal WM_INITDIALOG: return L"WM_INITDIALOG";

			equal WM_COMMAND: return L"WM_COMMAND";

			equal WM_SYSCOMMAND: return L"WM_SYSCOMMAND";

			equal WM_TIMER: return L"WM_TIMER";

			equal WM_HSCROLL: return L"WM_HSCROLL";

			equal WM_VSCROLL: return L"WM_VSCROLL";

			equal WM_INITMENU: return L"WM_INITMENU";

			equal WM_INITMENUPOPUP: return L"WM_INITMENUPOPUP";




			equal WM_MENUSELECT: return L"WM_MENUSELECT";

			equal WM_MENUCHAR: return L"WM_MENUCHAR";

			equal WM_ENTERIDLE: return L"WM_ENTERIDLE";




			equal WM_MENURBUTTONUP: return L"WM_MENURBUTTONUP";

			equal WM_MENUDRAG: return L"WM_MENUDRAG";

			equal WM_MENUGETOBJECT: return L"WM_MENUGETOBJECT";

			equal WM_UNINITMENUPOPUP: return L"WM_UNINITMENUPOPUP";

			equal WM_MENUCOMMAND: return L"WM_MENUCOMMAND";




			equal WM_CHANGEUISTATE: return L"WM_CHANGEUISTATE";

			equal WM_UPDATEUISTATE: return L"WM_UPDATEUISTATE";

			equal WM_QUERYUISTATE: return L"WM_QUERYUISTATE";




			equal WM_CTLCOLORMSGBOX: return L"WM_CTLCOLORMSGBOX";

			equal WM_CTLCOLOREDIT: return L"WM_CTLCOLOREDIT";

			equal WM_CTLCOLORLISTBOX: return L"WM_CTLCOLORLISTBOX";

			equal WM_CTLCOLORBTN: return L"WM_CTLCOLORBTN";

			equal WM_CTLCOLORDLG: return L"WM_CTLCOLORDLG";

			equal WM_CTLCOLORSCROLLBAR: return L"WM_CTLCOLORSCROLLBAR";

			equal WM_CTLCOLORSTATIC: return L"WM_CTLCOLORSTATIC";




			equal WM_MOUSEMOVE: return L"WM_MOUSEMOVE";

			equal WM_LBUTTONDOWN: return L"WM_LBUTTONDOWN";

			equal WM_LBUTTONUP: return L"WM_LBUTTONUP";

			equal WM_LBUTTONDBLCLK: return L"WM_LBUTTONDBLCLK";

			equal WM_RBUTTONDOWN: return L"WM_RBUTTONDOWN";

			equal WM_RBUTTONUP: return L"WM_RBUTTONUP";

			equal WM_RBUTTONDBLCLK: return L"WM_RBUTTONDBLCLK";

			equal WM_MBUTTONDOWN: return L"WM_MBUTTONDOWN";

			equal WM_MBUTTONUP: return L"WM_MBUTTONUP";

			equal WM_MBUTTONDBLCLK: return L"WM_MBUTTONDBLCLK";

			equal WM_MOUSEWHEEL: return L"WM_MOUSEWHEEL";

			equal WM_XBUTTONDOWN: return L"WM_XBUTTONDOWN";

			equal WM_XBUTTONUP: return L"WM_XBUTTONUP";

			equal WM_XBUTTONDBLCLK: return L"WM_XBUTTONDBLCLK";




			equal WM_PARENTNOTIFY: return L"WM_PARENTNOTIFY";

			equal WM_ENTERMENULOOP: return L"WM_ENTERMENULOOP";

			equal WM_EXITMENULOOP: return L"WM_EXITMENULOOP";

			equal WM_NEXTMENU: return L"WM_NEXTMENU";

			equal WM_SIZING: return L"WM_SIZING";

			equal WM_CAPTURECHANGED: return L"WM_CAPTURECHANGED";

			equal WM_MOVING: return L"WM_MOVING";




			equal WM_POWERBROADCAST: return L"WM_POWERBROADCAST";




			equal WM_DEVICECHANGE: return L"WM_DEVICECHANGE";




			equal WM_MDICREATE: return L"WM_MDICREATE";

			equal WM_MDIDESTROY: return L"WM_MDIDESTROY";

			equal WM_MDIACTIVATE: return L"WM_MDIACTIVATE";

			equal WM_MDIRESTORE: return L"WM_MDIRESTORE";

			equal WM_MDINEXT: return L"WM_MDINEXT";

			equal WM_MDIMAXIMIZE: return L"WM_MDIMAXIMIZE";

			equal WM_MDITILE: return L"WM_MDITILE";

			equal WM_MDICASCADE: return L"WM_MDICASCADE";

			equal WM_MDIICONARRANGE: return L"WM_MDIICONARRANGE";

			equal WM_MDIGETACTIVE: return L"WM_MDIGETACTIVE";




			equal WM_MDISETMENU: return L"WM_MDISETMENU";

			equal WM_ENTERSIZEMOVE: return L"WM_ENTERSIZEMOVE";

			equal WM_EXITSIZEMOVE: return L"WM_EXITSIZEMOVE";

			equal WM_DROPFILES: return L"WM_DROPFILES";

			equal WM_MDIREFRESHMENU: return L"WM_MDIREFRESHMENU";




			equal WM_IME_SETCONTEXT: return L"WM_IME_SETCONTEXT";




			equal WM_IME_NOTIFY: return L"WM_IME_NOTIFY";




			equal WM_IME_CONTROL: return L"WM_IME_CONTROL";

			equal WM_IME_COMPOSITIONFULL: return L"WM_IME_COMPOSITIONFULL";




			equal WM_IME_SELECT: return L"WM_IME_SELECT";




			equal WM_IME_CHAR: return L"WM_IME_CHAR";




			equal WM_IME_REQUEST: return L"WM_IME_REQUEST";




			equal WM_IME_KEYDOWN: return L"WM_IME_KEYDOWN";

			equal WM_IME_KEYUP: return L"WM_IME_KEYUP";




			equal WM_MOUSEHOVER: return L"WM_MOUSEHOVER";

			equal WM_MOUSELEAVE: return L"WM_MOUSELEAVE";

			equal WM_NCMOUSEHOVER: return L"WM_NCMOUSEHOVER";

			equal WM_NCMOUSELEAVE: return L"WM_NCMOUSELEAVE";

			equal WM_WTSSESSION_CHANGE: return L"WM_WTSSESSION_CHANGE";




			equal WM_TABLET_FIRST: return L"WM_TABLET_FIRST";

			equal WM_TABLET_LAST: return L"WM_TABLET_LAST";




			equal WM_CUT: return L"WM_CUT";

			equal WM_COPY: return L"WM_COPY";

			equal WM_PASTE: return L"WM_PASTE";

			equal WM_CLEAR: return L"WM_CLEAR";

			equal WM_UNDO: return L"WM_UNDO";

			equal WM_RENDERFORMAT: return L"WM_RENDERFORMAT";

			equal WM_RENDERALLFORMATS: return L"WM_RENDERALLFORMATS";

			equal WM_DESTROYCLIPBOARD: return L"WM_DESTROYCLIPBOARD";

			equal WM_DRAWCLIPBOARD: return L"WM_DRAWCLIPBOARD";

			equal WM_PAINTCLIPBOARD: return L"WM_PAINTCLIPBOARD";

			equal WM_VSCROLLCLIPBOARD: return L"WM_VSCROLLCLIPBOARD";

			equal WM_SIZECLIPBOARD: return L"WM_SIZECLIPBOARD";

			equal WM_ASKCBFORMATNAME: return L"WM_ASKCBFORMATNAME";

			equal WM_CHANGECBCHAIN: return L"WM_CHANGECBCHAIN";

			equal WM_HSCROLLCLIPBOARD: return L"WM_HSCROLLCLIPBOARD";

			equal WM_QUERYNEWPALETTE: return L"WM_QUERYNEWPALETTE";

			equal WM_PALETTEISCHANGING: return L"WM_PALETTEISCHANGING";

			equal WM_PALETTECHANGED: return L"WM_PALETTECHANGED";

			equal WM_HOTKEY: return L"WM_HOTKEY";




			equal WM_PRINT: return L"WM_PRINT";

			equal WM_PRINTCLIENT: return L"WM_PRINTCLIENT";




			equal WM_APPCOMMAND: return L"WM_APPCOMMAND";




			equal WM_THEMECHANGED: return L"WM_THEMECHANGED";




			equal WM_CLIPBOARDUPDATE: return L"WM_CLIPBOARDUPDATE";




			equal EM_GETSEL: return L"EM_GETSEL";

			equal EM_SETSEL: return L"EM_SETSEL";

			equal EM_GETRECT: return L"EM_GETFramework::RECT";

			equal EM_SETRECT: return L"EM_SETFramework::RECT";

			equal EM_SETRECTNP: return L"EM_SETFramework::RECTNP";

			equal EM_SCROLL: return L"EM_SCROLL";

			equal EM_LINESCROLL: return L"EM_LINESCROLL";

			equal EM_SCROLLCARET: return L"EM_SCROLLCARET";

			equal EM_GETMODIFY: return L"EM_GETMODIFY";

			equal EM_SETMODIFY: return L"EM_SETMODIFY";

			equal EM_GETLINECOUNT: return L"EM_GETLINECOUNT";

			equal EM_LINEINDEX: return L"EM_LINEINDEX";

			equal EM_SETHANDLE: return L"EM_SETHANDLE";

			equal EM_GETHANDLE: return L"EM_GETHANDLE";

			equal EM_GETTHUMB: return L"EM_GETTHUMB";

			equal EM_LINELENGTH: return L"EM_LINELENGTH";

			equal EM_REPLACESEL: return L"EM_REPLACESEL";

			equal EM_GETLINE: return L"EM_GETLINE";

			equal EM_CANUNDO: return L"EM_CANUNDO";

			equal EM_UNDO: return L"EM_UNDO";

			equal EM_FMTLINES: return L"EM_FMTLINES";

			equal EM_LINEFROMCHAR: return L"EM_LINEFROMCHAR";

			equal EM_SETTABSTOPS: return L"EM_SETTABSTOPS";

			equal EM_SETPASSWORDCHAR: return L"EM_SETPASSWORDCHAR";

			equal EM_EMPTYUNDOBUFFER: return L"EM_EMPTYUNDOBUFFER";

			equal EM_GETFIRSTVISIBLELINE: return L"EM_GETFIRSTVISIBLELINE";

			equal EM_SETREADONLY: return L"EM_SETREADONLY";

			equal EM_SETWORDBREAKPROC: return L"EM_SETWORDBREAKPROC";

			equal EM_GETWORDBREAKPROC: return L"EM_GETWORDBREAKPROC";

			equal EM_GETPASSWORDCHAR: return L"EM_GETPASSWORDCHAR";

			equal EM_SETMARGINS: return L"EM_SETMARGINS";

			equal EM_GETMARGINS: return L"EM_GETMARGINS";

			equal EM_SETLIMITTEXT: return L"EM_SETLIMITTEXT";

			equal EM_GETLIMITTEXT: return L"EM_GETLIMITTEXT";

			equal EM_POSFROMCHAR: return L"EM_POSFROMCHAR";

			equal EM_CHARFROMPOS: return L"EM_CHARFROMPOS";

			equal EM_SETIMESTATUS: return L"EM_SETIMESTATUS";

			equal EM_GETIMESTATUS: return L"EM_GETIMESTATUS";

			other: return null;
		}
	}




	static
	proc
	Сформировать_Описание_wParam
	(
		readonly Framework::UINT Сообщение,
		readonly Framework::WPARAM wParam,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	)
	{
		if (Буфер == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Буфер == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Длина_Буфера_В_Символах == 0)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Длина_Буфера_В_Символах == 0";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Буфер[0] = 0;




		branch (Сообщение)
		{
			equal WM_ACTIVATEAPP:
			{
				if (wParam)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Окно активируется"				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Окно деактивируется"				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				break;
			}




			equal WM_IME_SETCONTEXT:
			{
				if (wParam)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,							// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Window is active"				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,							// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Window is inactive"			// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				break;
			}




			equal WM_IME_NOTIFY:
			{
				branch (wParam)
				{
					equal IMN_CHANGECANDIDATE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_CHANGECANDIDATE"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_CLOSECANDIDATE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_CLOSECANDIDATE"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_CLOSESTATUSWINDOW:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_CLOSESTATUSWINDOW"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_GUIDELINE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_GUIDELINE"				// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_OPENCANDIDATE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_OPENCANDIDATE"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_OPENSTATUSWINDOW:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_OPENSTATUSWINDOW"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCANDIDATEPOS:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETCANDIDATEPOS"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCOMPOSITIONFONT:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETCOMPOSITIONFONT"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCOMPOSITIONWINDOW:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETCOMPOSITIONWINDOW"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCONVERSIONMODE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETCONVERSIONMODE"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETOPENSTATUS:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETOPENSTATUS"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETSENTENCEMODE:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETSENTENCEMODE"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETSTATUSWINDOWPOS:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMN_SETSTATUSWINDOWPOS"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}
				}

				break;
			}




			equal WM_IME_SELECT:
			{
				if (wParam)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Specified IME is selected"		// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,											// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,						// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"Specified IME is no longer selected"			// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				break;
			}




			equal WM_IME_REQUEST:
			{
				branch (wParam)
				{
					equal IMR_CANDIDATEWINDOW:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_CANDIDATEWINDOW"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_COMPOSITIONFONT:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_COMPOSITIONFONT"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_COMPOSITIONWINDOW:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_COMPOSITIONWINDOW"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_CONFIRMRECONVERTSTRING:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,								// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_CONFIRMRECONVERTSTRING"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_DOCUMENTFEED:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_DOCUMENTFEED"				// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_QUERYCHARPOSITION:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_QUERYCHARPOSITION"		// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_RECONVERTSTRING:
					{
						Строка::Uni_16_Le::Добавить_В_Конец
						(
							Буфер,							// uni_16_le * readonly Назначение
							Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							L"IMR_RECONVERTSTRING"			// readonly uni_16_le * readonly Добавить_В_Конец
						);

						break;
					}
				}

				break;
			}
		}
	}




	static
	proc
	Сформировать_Описание_lParam
	(
		readonly Framework::UINT Сообщение,
		readonly Framework::LPARAM lParam,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	)
	{
		if (Буфер == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Буфер == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Длина_Буфера_В_Символах == 0)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Длина_Буфера_В_Символах == 0";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Буфер[0] = 0;




		branch (Сообщение)
		{
			equal WM_ACTIVATEAPP:
			{
				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,											// uni_16_le * readonly Назначение
					Длина_Буфера_В_Символах,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"Id потока, который владеет окном"				// readonly uni_16_le * readonly Добавить_В_Конец
				);

				break;
			}




			equal WM_IME_COMPOSITION:
			{
				if (lParam & GCS_COMPATTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPATTR, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPCLAUSE)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPCLAUSE, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADSTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPREADSTR, "				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADATTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPREADATTR, "				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADCLAUSE)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPREADCLAUSE, "				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPSTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_COMPSTR, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_CURSORPOS)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_CURSORPOS, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_DELTASTART)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_DELTASTART, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTCLAUSE)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_RESULTCLAUSE, "				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTREADCLAUSE)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_RESULTREADCLAUSE, "			// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTREADSTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_RESULTREADSTR, "				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTSTR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"GCS_RESULTSTR, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & CS_INSERTCHAR)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"CS_INSERTCHAR, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				if (lParam & CS_NOMOVECARET)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,								// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						L"CS_NOMOVECARET, "					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				break;
			}




			equal WM_IME_SELECT:
			{
				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,									// uni_16_le * readonly Назначение
					Длина_Буфера_В_Символах,				// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"Input locale identifier"				// readonly uni_16_le * readonly Добавить_В_Конец
				);




				if ((lParam & 0xFFFF) == 0x0409)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,							// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						L" (English US)"				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}
				else if ((lParam & 0xFFFF) == 0x0419)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,							// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						L" (Русский)"					// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}
				else if ((lParam & 0xFFFF) == 0x0422)
				{
					Строка::Uni_16_Le::Добавить_В_Конец
					(
						Буфер,							// uni_16_le * readonly Назначение
						Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						L" (Українська)"				// readonly uni_16_le * readonly Добавить_В_Конец
					);
				}

				break;
			}
		}
	}




	proc
	Запись_Оконное_Сообщение
	(
		readonly Framework::HWND Описатель_Окна,
		readonly Framework::UINT Сообщение,
		readonly Framework::WPARAM wParam,
		readonly Framework::LPARAM lParam
	)
	{
		try
		{
			readonly uint Длина_Буфера = 2000;

			uni_16_le Буфер[Длина_Буфера];

			Буфер[0] = 0;




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,																	// uni_16_le * readonly Назначение
				Длина_Буфера,															// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"--------------------------------------------------------\r\n"			// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,									// uni_16_le * readonly Назначение
				Длина_Буфера,							// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"Оконное сообщение:\r\n\r\n"			// readonly uni_16_le * readonly Добавить_В_Конец
			);




			readonly uint Длина_Шестнадцатеричного_Буфера_В_Символах = 100;

			uni_16_le Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Шестнадцатеричный_Буфер,
				Длина_Шестнадцатеричного_Буфера_В_Символах,
				L"0x%llX",
				Описатель_Окна
			);

			Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера_В_Символах - 1] = 0;




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"hWnd = "				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,								// uni_16_le * readonly Назначение
				Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
				Шестнадцатеричный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"\r\n"					// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Framework::_snwprintf
			(
				Шестнадцатеричный_Буфер,
				Длина_Шестнадцатеричного_Буфера_В_Символах,
				L"0x%llX",
				Сообщение
			);

			Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера_В_Символах - 1] = 0;




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"Сообщение = "				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,								// uni_16_le * readonly Назначение
				Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
				Шестнадцатеричный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"\r\n"					// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Framework::_snwprintf
			(
				Шестнадцатеричный_Буфер,
				Длина_Шестнадцатеричного_Буфера_В_Символах,
				L"0x%llX",
				wParam
			);

			Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера_В_Символах - 1] = 0;




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"wParam = "				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,								// uni_16_le * readonly Назначение
				Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
				Шестнадцатеричный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"\r\n"					// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Framework::_snwprintf
			(
				Шестнадцатеричный_Буфер,
				Длина_Шестнадцатеричного_Буфера_В_Символах,
				L"0x%llX",
				lParam
			);

			Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера_В_Символах - 1] = 0;




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,					// uni_16_le * readonly Назначение
				Длина_Буфера,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"lParam = "				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,								// uni_16_le * readonly Назначение
				Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
				Шестнадцатеричный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера,				// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"\r\n\r\n"					// readonly uni_16_le * readonly Добавить_В_Конец
			);




			readonly uni_16_le * readonly Мнемоника_Сообщения = Мнемоника_Оконного_Сообщения(Сообщение);




			if (Мнемоника_Сообщения != null)
			{
				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"Мнемоника сообщения = "			// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					Мнемоника_Сообщения					// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,						// uni_16_le * readonly Назначение
					Длина_Буфера,				// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"\r\n"						// readonly uni_16_le * readonly Добавить_В_Конец
				);
			}




			readonly uint Длина_Вспомогательного_Буфера_В_Символах = 500;

			uni_16_le Вспомогательный_Буфер[Длина_Вспомогательного_Буфера_В_Символах];




			Сформировать_Описание_wParam
			(
				Сообщение,										// readonly Framework::UINT Сообщение
				wParam,											// readonly Framework::WPARAM wParam
				Вспомогательный_Буфер,							// uni_16_le * readonly Буфер
				Длина_Вспомогательного_Буфера_В_Символах		// readonly uint Длина_Буфера_В_Символах
			);




			if (Строка::Uni_16_Le::Длина_В_Символах(Вспомогательный_Буфер) > 0)
			{
				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"Описание wParam = "				// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					Вспомогательный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,						// uni_16_le * readonly Назначение
					Длина_Буфера,				// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"\r\n"						// readonly uni_16_le * readonly Добавить_В_Конец
				);
			}




			Сформировать_Описание_lParam
			(
				Сообщение,										// readonly Framework::UINT Сообщение
				lParam,											// readonly Framework::LPARAM lParam
				Вспомогательный_Буфер,							// uni_16_le * readonly Буфер
				Длина_Вспомогательного_Буфера_В_Символах		// readonly uint Длина_Буфера_В_Символах
			);




			if (Строка::Uni_16_Le::Длина_В_Символах(Вспомогательный_Буфер) > 0)
			{
				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"Описание lParam = "				// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,								// uni_16_le * readonly Назначение
					Длина_Буфера,						// readonly uint Длина_Буфера_Назначения_В_Байтах
					Вспомогательный_Буфер				// readonly uni_16_le * readonly Добавить_В_Конец
				);

				Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,						// uni_16_le * readonly Назначение
					Длина_Буфера,				// readonly uint Длина_Буфера_Назначения_В_Байтах
					L"\r\n"						// readonly uni_16_le * readonly Добавить_В_Конец
				);
			}




			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,																											// uni_16_le * readonly Назначение
				Длина_Буфера,																									// readonly uint Длина_Буфера_Назначения_В_Байтах
				L"------------------------------------------------------------------------------------------------\r\n"			// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Журнал::Запись(Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}
}




namespace Окно
{
	/// <remarks>
	/// Функция помещена в конец по той причине, что отменяет определение макроса length -
	/// возникает конфликт с именем поля length.
	/// </remarks>
	bool
	get_window_normal_placement(readonly Framework::HWND window, Framework::RECT * rectangle)
	{
		Framework::WINDOWPLACEMENT Структура;




		#ifdef length
			#undef length
		#endif

		Структура.length = sizeof(Framework::WINDOWPLACEMENT);




		if (!Framework::GetWindowPlacement(window, &Структура))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetWindowPlacement()";

			Исключение_Окна.GetLastError = Framework::GetLastError();

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		rectangle->top = Структура.rcNormalPosition.top;

		rectangle->bottom = Структура.rcNormalPosition.bottom;

		rectangle->left = Структура.rcNormalPosition.left;

		rectangle->right = Структура.rcNormalPosition.right;




		return true;
	}
}
