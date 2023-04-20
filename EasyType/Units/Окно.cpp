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




		Framework::BOOL Результат = Framework::InitCommonControlsEx(&Init_Common_Controls_Ex);

		if (!Результат)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в InitCommonControlsEx()";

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

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}

		if (!GetWindowRect(screen, rectangle))
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в GetWindowRect()";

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

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Framework::LRESULT result = Framework::SendMessageW(combo_box, CB_SETITEMDATA, (Framework::WPARAM)index, (Framework::LPARAM)value);

		if (result == CB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(CB_SETITEMDATA)";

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

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}




		Framework::LRESULT result = Framework::SendMessageW(list_box, LB_SETITEMDATA, (Framework::WPARAM)index, (Framework::LPARAM)value);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_SETITEMDATA)";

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




		result = Framework::SendMessageW(list_box, LB_GETTEXT, (Framework::WPARAM)index, (Framework::LPARAM)string);

		if (result == LB_ERR)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXT)";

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




		Framework::LRESULT Результат = Framework::SendMessageW(window, WM_GETTEXT, (Framework::WPARAM)buffer_length, (Framework::LPARAM)buffer);

		if (Результат < 0)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SendMessageW(WM_GETTEXT)";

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
			id,			// [in] int    nIDDlgItem
			string		// [in] LPCSTR lpString
		);

		if (!Результат)
		{
			Исключение_Окна Исключение_Окна;

			Исключение_Окна.Сообщение = L"Ошибка в SetDlgItemTextW()";

			Исключение_Окна.Файл = __FILEW__;

			Исключение_Окна.Номер_Строки = __LINE__;

			throw Исключение_Окна;
		}
	}
}




namespace Журнал
{
	proc
	Запись_Оконного_Сообщения(readonly generic * readonly Описатель_Окна, readonly uint64 Message, readonly uint64 wParam, readonly uint64 lParam)
	{
		readonly uint32 buffer_length = 500;

		ascii8 buffer[buffer_length];

		buffer[0] = 0;




		readonly uint32 Window_Handle_0x_Buffer_Length = 50;

		ascii8 Window_Handle_0x_Buffer[Window_Handle_0x_Buffer_Length];




		Framework::snprintf(Window_Handle_0x_Buffer, Window_Handle_0x_Buffer_Length, "0x%llX", Описатель_Окна);

		Window_Handle_0x_Buffer[Window_Handle_0x_Buffer_Length - 1] = 0;




		readonly uint32 Message_0x_Buffer_Length = 50;

		ascii8 Message_0x_Buffer[Message_0x_Buffer_Length];




		Framework::snprintf(Message_0x_Buffer, Message_0x_Buffer_Length, "0x%llX", Message);
		Message_0x_Buffer[Message_0x_Buffer_Length - 1] = 0;




		readonly uint32 wParam_0x_Buffer_Length = 50;

		ascii8 wParam_0x_Buffer[wParam_0x_Buffer_Length];




		Framework::snprintf(wParam_0x_Buffer, wParam_0x_Buffer_Length, "0x%llX", wParam);

		wParam_0x_Buffer[wParam_0x_Buffer_Length - 1] = 0;




		readonly uint32 lParam_0x_Buffer_Length = 50;

		ascii8 lParam_0x_Buffer[lParam_0x_Buffer_Length];




		Framework::snprintf(lParam_0x_Buffer, lParam_0x_Buffer_Length, "0x%llX", lParam);

		lParam_0x_Buffer[lParam_0x_Buffer_Length - 1] = 0;




		Строка::Ascii_8::Добавить_В_Конец
		(
			(ascii8 *)buffer,						// ascii8 * readonly Назначение
			buffer_length,							// readonly uint Длина_Буфера_Назначения_В_Байтах
			"Window Message: Framework::HWND = "	// readonly ascii8 * readonly Добавить_В_Конец
		);

		Строка::Ascii_8::Добавить_В_Конец
		(
			(ascii8 *)buffer,		// ascii8 * readonly Назначение
			buffer_length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
			Window_Handle_0x_Buffer	// readonly ascii8 * readonly Добавить_В_Конец
		);




		if (Message != WM_GETTEXT)
		{
			readonly uint32 uni_16_le_buffer_length = 200;

			uni_16_le uni_16_le_buffer[uni_16_le_buffer_length];




			readonly uint32 ascii8_buffer_length = 200;

			ascii8 ascii8_buffer[ascii8_buffer_length];




			Окно::Получить_Текст((Framework::HWND)Описатель_Окна, uni_16_le_buffer, uni_16_le_buffer_length);




			uni_16_le_buffer[uni_16_le_buffer_length - 1] = 0;

			Строка::Преобразование::Uni_16_Le_В_Ascii_8
			(
				uni_16_le_buffer,
				ascii8_buffer,
				ascii8_buffer_length
			);




			Строка::Ascii_8::Добавить_В_Конец
			(
				(ascii8 *)buffer,		// ascii8 * readonly Назначение
				buffer_length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				"; Window Text = "		// readonly ascii8 * readonly Добавить_В_Конец
			);

			Строка::Ascii_8::Добавить_В_Конец
			(
				(ascii8 *)buffer,		// ascii8 * readonly Назначение
				buffer_length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
				ascii8_buffer				// readonly ascii8 * readonly Добавить_В_Конец
			);
		}

		readonly ascii8 * MessageText = null;

		readonly uint32 wParam_Buffer_Length = 400;
		ascii8 wParam_Buffer[wParam_Buffer_Length];
		wParam_Buffer[0] = 0;

		readonly uint32 lParamBufferLength = 400;
		ascii8 lParamBuffer[lParamBufferLength];
		lParamBuffer[0] = 0;

		branch (Message)
		{
			equal WM_NULL: { MessageText = (readonly ascii8 *)"WM_NULL"; break; }
			equal WM_CREATE: { MessageText = (readonly ascii8 *)"WM_CREATE"; break; }
			equal WM_DESTROY: { MessageText = (readonly ascii8 *)"WM_DESTROY"; break; }
			equal WM_MOVE: { MessageText = (readonly ascii8 *)"WM_MOVE"; break; }
			equal WM_SIZE: { MessageText = (readonly ascii8 *)"WM_SIZE"; break; }
			equal WM_ACTIVATE: { MessageText = (readonly ascii8 *)"WM_ACTIVATE"; break; }

			equal WM_SETFOCUS: { MessageText = (readonly ascii8 *)"WM_SETFOCUS"; break; }
			equal WM_KILLFOCUS: { MessageText = (readonly ascii8 *)"WM_KILLFOCUS"; break; }
			equal WM_ENABLE: { MessageText = (readonly ascii8 *)"WM_ENABLE"; break; }
			equal WM_SETREDRAW: { MessageText = (readonly ascii8 *)"WM_SETREDRAW"; break; }
			equal WM_SETTEXT: { MessageText = (readonly ascii8 *)"WM_SETTEXT"; break; }
			equal WM_GETTEXT: { MessageText = (readonly ascii8 *)"WM_GETTEXT"; break; }
			equal WM_GETTEXTLENGTH: { MessageText = (readonly ascii8 *)"WM_GETTEXTLENGTH"; break; }
			equal WM_PAINT: { MessageText = (readonly ascii8 *)"WM_PAINT"; break; }
			equal WM_CLOSE: { MessageText = (readonly ascii8 *)"WM_CLOSE"; break; }

			equal WM_QUERYENDSESSION: { MessageText = (readonly ascii8 *)"WM_QUERYENDSESSION"; break; }
			equal WM_QUERYOPEN: { MessageText = (readonly ascii8 *)"WM_QUERYOPEN"; break; }
			equal WM_ENDSESSION: { MessageText = (readonly ascii8 *)"WM_ENDSESSION"; break; }

			equal WM_QUIT: { MessageText = (readonly ascii8 *)"WM_QUIT"; break; }
			equal WM_ERASEBKGND: { MessageText = (readonly ascii8 *)"WM_ERASEBKGND"; break; }
			equal WM_SYSCOLORCHANGE: { MessageText = (readonly ascii8 *)"WM_SYSCOLORCHANGE"; break; }
			equal WM_SHOWWINDOW: { MessageText = (readonly ascii8 *)"WM_SHOWWINDOW"; break; }
			equal WM_WININICHANGE: { MessageText = (readonly ascii8 *)"WM_WININICHANGE"; break; }

			equal WM_DEVMODECHANGE: { MessageText = (readonly ascii8 *)"WM_DEVMODECHANGE"; break; }

			equal WM_ACTIVATEAPP:
			{
				MessageText = (readonly ascii8 *)"WM_ACTIVATEAPP";

				if (wParam)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)wParam_Buffer,			// ascii8 * readonly Назначение
						wParam_Buffer_Length,				// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Window is being activated"			// readonly ascii8 * readonly Добавить_В_Конец
					);

					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,												// ascii8 * readonly Назначение
						lParamBufferLength,													// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Id of the thread that owns the window being DEactivated = "		// readonly ascii8 * readonly Добавить_В_Конец
					);

					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						lParam_0x_Buffer				// readonly ascii8 * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)wParam_Buffer,				// ascii8 * readonly Назначение
						wParam_Buffer_Length,					// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Window is being DEactivated"			// readonly ascii8 * readonly Добавить_В_Конец
					);

					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,											// ascii8 * readonly Назначение
						lParamBufferLength,												// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Id of the thread that owns the window being activated = "		// readonly ascii8 * readonly Добавить_В_Конец
					);

					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						lParam_0x_Buffer				// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				break;
			}

			equal WM_FONTCHANGE: { MessageText = (readonly ascii8 *)"WM_FONTCHANGE"; break; }
			equal WM_TIMECHANGE: { MessageText = (readonly ascii8 *)"WM_TIMECHANGE"; break; }
			equal WM_CANCELMODE: { MessageText = (readonly ascii8 *)"WM_CANCELMODE"; break; }
			equal WM_SETCURSOR: { MessageText = (readonly ascii8 *)"WM_SETCURSOR"; break; }
			equal WM_MOUSEACTIVATE: { MessageText = (readonly ascii8 *)"WM_MOUSEACTIVATE"; break; }
			equal WM_CHILDACTIVATE: { MessageText = (readonly ascii8 *)"WM_CHILDACTIVATE"; break; }
			equal WM_QUEUESYNC: { MessageText = (readonly ascii8 *)"WM_QUEUESYNC"; break; }
			equal WM_GETMINMAXINFO: { MessageText = (readonly ascii8 *)"WM_GETMINMAXINFO"; break; }

			equal WM_PAINTICON: { MessageText = (readonly ascii8 *)"WM_PAINTICON"; break; }
			equal WM_ICONERASEBKGND: { MessageText = (readonly ascii8 *)"WM_ICONERASEBKGND"; break; }
			equal WM_NEXTDLGCTL: { MessageText = (readonly ascii8 *)"WM_NEXTDLGCTL"; break; }
			equal WM_SPOOLERSTATUS: { MessageText = (readonly ascii8 *)"WM_SPOOLERSTATUS"; break; }
			equal WM_DRAWITEM: { MessageText = (readonly ascii8 *)"WM_DRAWITEM"; break; }
			equal WM_MEASUREITEM: { MessageText = (readonly ascii8 *)"WM_MEASUREITEM"; break; }
			equal WM_DELETEITEM: { MessageText = (readonly ascii8 *)"WM_DELETEITEM"; break; }
			equal WM_VKEYTOITEM: { MessageText = (readonly ascii8 *)"WM_VKEYTOITEM"; break; }
			equal WM_CHARTOITEM: { MessageText = (readonly ascii8 *)"WM_CHARTOITEM"; break; }
			equal WM_SETFONT: { MessageText = (readonly ascii8 *)"WM_SETFONT"; break; }
			equal WM_GETFONT: { MessageText = (readonly ascii8 *)"WM_GETFONT"; break; }
			equal WM_SETHOTKEY: { MessageText = (readonly ascii8 *)"WM_SETHOTKEY"; break; }
			equal WM_GETHOTKEY: { MessageText = (readonly ascii8 *)"WM_GETHOTKEY"; break; }
			equal WM_QUERYDRAGICON: { MessageText = (readonly ascii8 *)"WM_QUERYDRAGICON"; break; }
			equal WM_COMPAREITEM: { MessageText = (readonly ascii8 *)"WM_COMPAREITEM"; break; }

			equal WM_GETOBJECT: { MessageText = (readonly ascii8 *)"WM_GETOBJECT"; break; }

			equal WM_COMPACTING: { MessageText = (readonly ascii8 *)"WM_COMPACTING"; break; }
			equal WM_COMMNOTIFY: { MessageText = (readonly ascii8 *)"WM_COMMNOTIFY"; break; }
			equal WM_WINDOWPOSCHANGING: { MessageText = (readonly ascii8 *)"WM_WINDOWPOSCHANGING"; break; }
			equal WM_WINDOWPOSCHANGED: { MessageText = (readonly ascii8 *)"WM_WINDOWPOSCHANGED"; break; }

			equal WM_POWER: { MessageText = (readonly ascii8 *)"WM_POWER"; break; }

			equal WM_COPYDATA: { MessageText = (readonly ascii8 *)"WM_COPYDATA"; break; }
			equal WM_CANCELJOURNAL: { MessageText = (readonly ascii8 *)"WM_CANCELJOURNAL"; break; }

			equal WM_NOTIFY: { MessageText = (readonly ascii8 *)"WM_NOTIFY"; break; }
			equal WM_INPUTLANGCHANGEREQUEST: { MessageText = (readonly ascii8 *)"WM_INPUTLANGCHANGEREQUEST"; break; }
			equal WM_INPUTLANGCHANGE: { MessageText = (readonly ascii8 *)"WM_INPUTLANGCHANGE"; break; }
			equal WM_TCARD: { MessageText = (readonly ascii8 *)"WM_TCARD"; break; }
			equal WM_HELP: { MessageText = (readonly ascii8 *)"WM_HELP"; break; }
			equal WM_USERCHANGED: { MessageText = (readonly ascii8 *)"WM_USERCHANGED"; break; }
			equal WM_NOTIFYFORMAT: { MessageText = (readonly ascii8 *)"WM_NOTIFYFORMAT"; break; }

			equal WM_CONTEXTMENU: { MessageText = (readonly ascii8 *)"WM_CONTEXTMENU"; break; }
			equal WM_STYLECHANGING: { MessageText = (readonly ascii8 *)"WM_STYLECHANGING"; break; }
			equal WM_STYLECHANGED: { MessageText = (readonly ascii8 *)"WM_STYLECHANGED"; break; }
			equal WM_DISPLAYCHANGE: { MessageText = (readonly ascii8 *)"WM_DISPLAYCHANGE"; break; }
			equal WM_GETICON: { MessageText = (readonly ascii8 *)"WM_GETICON"; break; }
			equal WM_SETICON: { MessageText = (readonly ascii8 *)"WM_SETICON"; break; }

			equal WM_NCCREATE: { MessageText = (readonly ascii8 *)"WM_NCCREATE"; break; }
			equal WM_NCDESTROY: { MessageText = (readonly ascii8 *)"WM_NCDESTROY"; break; }
			equal WM_NCCALCSIZE: { MessageText = (readonly ascii8 *)"WM_NCCALCSIZE"; break; }
			equal WM_NCHITTEST: { MessageText = (readonly ascii8 *)"WM_NCHITTEST"; break; }
			equal WM_NCPAINT: { MessageText = (readonly ascii8 *)"WM_NCPAINT"; break; }
			equal WM_NCACTIVATE: { MessageText = (readonly ascii8 *)"WM_NCACTIVATE"; break; }
			equal WM_GETDLGCODE: { MessageText = (readonly ascii8 *)"WM_GETDLGCODE"; break; }

			equal WM_SYNCPAINT: { MessageText = (readonly ascii8 *)"WM_SYNCPAINT"; break; }

			equal WM_NCMOUSEMOVE: { MessageText = (readonly ascii8 *)"WM_NCMOUSEMOVE"; break; }
			equal WM_NCLBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_NCLBUTTONDOWN"; break; }
			equal WM_NCLBUTTONUP: { MessageText = (readonly ascii8 *)"WM_NCLBUTTONUP"; break; }
			equal WM_NCLBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_NCLBUTTONDBLCLK"; break; }
			equal WM_NCRBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_NCRBUTTONDOWN"; break; }
			equal WM_NCRBUTTONUP: { MessageText = (readonly ascii8 *)"WM_NCRBUTTONUP"; break; }
			equal WM_NCRBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_NCRBUTTONDBLCLK"; break; }
			equal WM_NCMBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_NCMBUTTONDOWN"; break; }
			equal WM_NCMBUTTONUP: { MessageText = (readonly ascii8 *)"WM_NCMBUTTONUP"; break; }
			equal WM_NCMBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_NCMBUTTONDBLCLK"; break; }

			equal WM_NCXBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_NCXBUTTONDOWN"; break; }
			equal WM_NCXBUTTONUP: { MessageText = (readonly ascii8 *)"WM_NCXBUTTONUP"; break; }
			equal WM_NCXBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_NCXBUTTONDBLCLK"; break; }

			equal WM_INPUT_DEVICE_CHANGE: { MessageText = (readonly ascii8 *)"WM_INPUT_DEVICE_CHANGE"; break; }

			equal WM_INPUT: { MessageText = (readonly ascii8 *)"WM_INPUT"; break; }

			equal WM_KEYDOWN: { MessageText = (readonly ascii8 *)"WM_KEYDOWN"; break; }
			equal WM_KEYUP: { MessageText = (readonly ascii8 *)"WM_KEYUP"; break; }
			equal WM_CHAR: { MessageText = (readonly ascii8 *)"WM_CHAR"; break; }
			equal WM_DEADCHAR: { MessageText = (readonly ascii8 *)"WM_DEADCHAR"; break; }
			equal WM_SYSKEYDOWN: { MessageText = (readonly ascii8 *)"WM_SYSKEYDOWN"; break; }
			equal WM_SYSKEYUP: { MessageText = (readonly ascii8 *)"WM_SYSKEYUP"; break; }
			equal WM_SYSCHAR: { MessageText = (readonly ascii8 *)"WM_SYSCHAR"; break; }
			equal WM_SYSDEADCHAR: { MessageText = (readonly ascii8 *)"WM_SYSDEADCHAR"; break; }
			equal WM_UNICHAR: { MessageText = (readonly ascii8 *)"WM_UNICHAR"; break; }
			equal UNICODE_NOCHAR: { MessageText = (readonly ascii8 *)"UNICODE_NOCHAR"; break; }

			equal WM_IME_STARTCOMPOSITION: { MessageText = (readonly ascii8 *)"WM_IME_STARTCOMPOSITION"; break; }
			equal WM_IME_ENDCOMPOSITION: { MessageText = (readonly ascii8 *)"WM_IME_ENDCOMPOSITION"; break; }

			equal WM_IME_COMPOSITION:
			{
				MessageText = (readonly ascii8 *)"WM_IME_COMPOSITION";

				if (lParam & GCS_COMPATTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPATTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPCLAUSE)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPCLAUSE, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADSTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPREADSTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADATTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPREADATTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPREADCLAUSE)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPREADCLAUSE, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_COMPSTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_COMPSTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_CURSORPOS)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_CURSORPOS, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_DELTASTART)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_DELTASTART, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTCLAUSE)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_RESULTCLAUSE, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTREADCLAUSE)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_RESULTREADCLAUSE, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTREADSTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_RESULTREADSTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & GCS_RESULTSTR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"GCS_RESULTSTR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & CS_INSERTCHAR)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"CS_INSERTCHAR, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				if (lParam & CS_NOMOVECARET)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)lParamBuffer,		// ascii8 * readonly Назначение
						lParamBufferLength,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"CS_NOMOVECARET, "			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				break;
			}

			equal WM_INITDIALOG: { MessageText = (readonly ascii8 *)"WM_INITDIALOG"; break; }
			equal WM_COMMAND: { MessageText = (readonly ascii8 *)"WM_COMMAND"; break; }
			equal WM_SYSCOMMAND: { MessageText = (readonly ascii8 *)"WM_SYSCOMMAND"; break; }
			equal WM_TIMER: { MessageText = (readonly ascii8 *)"WM_TIMER"; break; }
			equal WM_HSCROLL: { MessageText = (readonly ascii8 *)"WM_HSCROLL"; break; }
			equal WM_VSCROLL: { MessageText = (readonly ascii8 *)"WM_VSCROLL"; break; }
			equal WM_INITMENU: { MessageText = (readonly ascii8 *)"WM_INITMENU"; break; }
			equal WM_INITMENUPOPUP: { MessageText = (readonly ascii8 *)"WM_INITMENUPOPUP"; break; }

			equal WM_MENUSELECT: { MessageText = (readonly ascii8 *)"WM_MENUSELECT"; break; }
			equal WM_MENUCHAR: { MessageText = (readonly ascii8 *)"WM_MENUCHAR"; break; }
			equal WM_ENTERIDLE: { MessageText = (readonly ascii8 *)"WM_ENTERIDLE"; break; }

			equal WM_MENURBUTTONUP: { MessageText = (readonly ascii8 *)"WM_MENURBUTTONUP"; break; }
			equal WM_MENUDRAG: { MessageText = (readonly ascii8 *)"WM_MENUDRAG"; break; }
			equal WM_MENUGETOBJECT: { MessageText = (readonly ascii8 *)"WM_MENUGETOBJECT"; break; }
			equal WM_UNINITMENUPOPUP: { MessageText = (readonly ascii8 *)"WM_UNINITMENUPOPUP"; break; }
			equal WM_MENUCOMMAND: { MessageText = (readonly ascii8 *)"WM_MENUCOMMAND"; break; }

			equal WM_CHANGEUISTATE: { MessageText = (readonly ascii8 *)"WM_CHANGEUISTATE"; break; }
			equal WM_UPDATEUISTATE: { MessageText = (readonly ascii8 *)"WM_UPDATEUISTATE"; break; }
			equal WM_QUERYUISTATE: { MessageText = (readonly ascii8 *)"WM_QUERYUISTATE"; break; }

			equal WM_CTLCOLORMSGBOX: { MessageText = (readonly ascii8 *)"WM_CTLCOLORMSGBOX"; break; }
			equal WM_CTLCOLOREDIT: { MessageText = (readonly ascii8 *)"WM_CTLCOLOREDIT"; break; }
			equal WM_CTLCOLORLISTBOX: { MessageText = (readonly ascii8 *)"WM_CTLCOLORLISTBOX"; break; }
			equal WM_CTLCOLORBTN: { MessageText = (readonly ascii8 *)"WM_CTLCOLORBTN"; break; }
			equal WM_CTLCOLORDLG: { MessageText = (readonly ascii8 *)"WM_CTLCOLORDLG"; break; }
			equal WM_CTLCOLORSCROLLBAR: { MessageText = (readonly ascii8 *)"WM_CTLCOLORSCROLLBAR"; break; }
			equal WM_CTLCOLORSTATIC: { MessageText = (readonly ascii8 *)"WM_CTLCOLORSTATIC"; break; }

			equal WM_MOUSEMOVE: { MessageText = (readonly ascii8 *)"WM_MOUSEMOVE"; break; }
			equal WM_LBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_LBUTTONDOWN"; break; }
			equal WM_LBUTTONUP: { MessageText = (readonly ascii8 *)"WM_LBUTTONUP"; break; }
			equal WM_LBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_LBUTTONDBLCLK"; break; }
			equal WM_RBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_RBUTTONDOWN"; break; }
			equal WM_RBUTTONUP: { MessageText = (readonly ascii8 *)"WM_RBUTTONUP"; break; }
			equal WM_RBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_RBUTTONDBLCLK"; break; }
			equal WM_MBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_MBUTTONDOWN"; break; }
			equal WM_MBUTTONUP: { MessageText = (readonly ascii8 *)"WM_MBUTTONUP"; break; }
			equal WM_MBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_MBUTTONDBLCLK"; break; }
			equal WM_MOUSEWHEEL: { MessageText = (readonly ascii8 *)"WM_MOUSEWHEEL"; break; }
			equal WM_XBUTTONDOWN: { MessageText = (readonly ascii8 *)"WM_XBUTTONDOWN"; break; }
			equal WM_XBUTTONUP: { MessageText = (readonly ascii8 *)"WM_XBUTTONUP"; break; }
			equal WM_XBUTTONDBLCLK: { MessageText = (readonly ascii8 *)"WM_XBUTTONDBLCLK"; break; }

			equal WM_PARENTNOTIFY: { MessageText = (readonly ascii8 *)"WM_PARENTNOTIFY"; break; }
			equal WM_ENTERMENULOOP: { MessageText = (readonly ascii8 *)"WM_ENTERMENULOOP"; break; }
			equal WM_EXITMENULOOP: { MessageText = (readonly ascii8 *)"WM_EXITMENULOOP"; break; }
			equal WM_NEXTMENU: { MessageText = (readonly ascii8 *)"WM_NEXTMENU"; break; }
			equal WM_SIZING: { MessageText = (readonly ascii8 *)"WM_SIZING"; break; }
			equal WM_CAPTURECHANGED: { MessageText = (readonly ascii8 *)"WM_CAPTURECHANGED"; break; }
			equal WM_MOVING: { MessageText = (readonly ascii8 *)"WM_MOVING"; break; }

			equal WM_POWERBROADCAST: { MessageText = (readonly ascii8 *)"WM_POWERBROADCAST"; break; }

			equal WM_DEVICECHANGE: { MessageText = (readonly ascii8 *)"WM_DEVICECHANGE"; break; }

			equal WM_MDICREATE: { MessageText = (readonly ascii8 *)"WM_MDICREATE"; break; }
			equal WM_MDIDESTROY: { MessageText = (readonly ascii8 *)"WM_MDIDESTROY"; break; }
			equal WM_MDIACTIVATE: { MessageText = (readonly ascii8 *)"WM_MDIACTIVATE"; break; }
			equal WM_MDIRESTORE: { MessageText = (readonly ascii8 *)"WM_MDIRESTORE"; break; }
			equal WM_MDINEXT: { MessageText = (readonly ascii8 *)"WM_MDINEXT"; break; }
			equal WM_MDIMAXIMIZE: { MessageText = (readonly ascii8 *)"WM_MDIMAXIMIZE"; break; }
			equal WM_MDITILE: { MessageText = (readonly ascii8 *)"WM_MDITILE"; break; }
			equal WM_MDICASCADE: { MessageText = (readonly ascii8 *)"WM_MDICASCADE"; break; }
			equal WM_MDIICONARRANGE: { MessageText = (readonly ascii8 *)"WM_MDIICONARRANGE"; break; }
			equal WM_MDIGETACTIVE: { MessageText = (readonly ascii8 *)"WM_MDIGETACTIVE"; break; }

			equal WM_MDISETMENU: { MessageText = (readonly ascii8 *)"WM_MDISETMENU"; break; }
			equal WM_ENTERSIZEMOVE: { MessageText = (readonly ascii8 *)"WM_ENTERSIZEMOVE"; break; }
			equal WM_EXITSIZEMOVE: { MessageText = (readonly ascii8 *)"WM_EXITSIZEMOVE"; break; }
			equal WM_DROPFILES: { MessageText = (readonly ascii8 *)"WM_DROPFILES"; break; }
			equal WM_MDIREFRESHMENU: { MessageText = (readonly ascii8 *)"WM_MDIREFRESHMENU"; break; }

			equal WM_IME_SETCONTEXT:
			{
				MessageText = (readonly ascii8 *)"WM_IME_SETCONTEXT";

				if (wParam)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)wParam_Buffer,		// ascii8 * readonly Назначение
						wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Window is active"				// readonly ascii8 * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						(ascii8 *)wParam_Buffer,		// ascii8 * readonly Назначение
						wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Window is INactive"			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				break;
			}

			equal WM_IME_NOTIFY:
			{
				MessageText = (readonly ascii8 *)"WM_IME_NOTIFY";

				branch (wParam)
				{
					equal IMN_CHANGECANDIDATE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_CHANGECANDIDATE"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_CLOSECANDIDATE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_CLOSECANDIDATE"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_CLOSESTATUSWINDOW:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_CLOSESTATUSWINDOW"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_GUIDELINE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_GUIDELINE"				// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_OPENCANDIDATE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_OPENCANDIDATE"			// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_OPENSTATUSWINDOW:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_OPENSTATUSWINDOW"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCANDIDATEPOS:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETCANDIDATEPOS"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCOMPOSITIONFONT:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,					// ascii8 * readonly Назначение
							wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETCOMPOSITIONFONT"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCOMPOSITIONWINDOW:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,					// ascii8 * readonly Назначение
							wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETCOMPOSITIONWINDOW"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETCONVERSIONMODE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETCONVERSIONMODE"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETOPENSTATUS:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETOPENSTATUS"			// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETSENTENCEMODE:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETSENTENCEMODE"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMN_SETSTATUSWINDOWPOS:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,					// ascii8 * readonly Назначение
							wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMN_SETSTATUSWINDOWPOS"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}
				}

				break;
			}

			equal WM_IME_CONTROL: { MessageText = (readonly ascii8 *)"WM_IME_CONTROL"; break; }
			equal WM_IME_COMPOSITIONFULL: { MessageText = (readonly ascii8 *)"WM_IME_COMPOSITIONFULL"; break; }

			equal WM_IME_SELECT:
			{
				MessageText = (readonly ascii8 *)"WM_IME_SELECT";

				if (wParam)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						wParam_Buffer,					// ascii8 * readonly Назначение
						wParam_Buffer_Length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Specified IME is selected"		// readonly ascii8 * readonly Добавить_В_Конец
					);
				}
				else
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						wParam_Buffer,								// ascii8 * readonly Назначение
						wParam_Buffer_Length,						// readonly uint Длина_Буфера_Назначения_В_Байтах
						"Specified IME is no longer selected"		// readonly ascii8 * readonly Добавить_В_Конец
					);
				}




				Строка::Ascii_8::Добавить_В_Конец
				(
					lParamBuffer,						// ascii8 * readonly Назначение
					lParamBufferLength,					// readonly uint Длина_Буфера_Назначения_В_Байтах
					"Input locale identifier = "		// readonly ascii8 * readonly Добавить_В_Конец
				);

				Строка::Ascii_8::Добавить_В_Конец
				(
					lParamBuffer,			// ascii8 * readonly Назначение
					lParamBufferLength,		// readonly uint Длина_Буфера_Назначения_В_Байтах
					lParam_0x_Buffer			// readonly ascii8 * readonly Добавить_В_Конец
				);




				if ((lParam & 0xFFFF) == 0x0409)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						lParamBuffer,			// ascii8 * readonly Назначение
						lParamBufferLength,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						" (English US)"			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}
				else if ((lParam & 0xFFFF) == 0x0419)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						lParamBuffer,			// ascii8 * readonly Назначение
						lParamBufferLength,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						" (Russian RU)"			// readonly ascii8 * readonly Добавить_В_Конец
					);
				}
				else if ((lParam & 0xFFFF) == 0x0422)
				{
					Строка::Ascii_8::Добавить_В_Конец
					(
						lParamBuffer,			// ascii8 * readonly Назначение
						lParamBufferLength,		// readonly uint Длина_Буфера_Назначения_В_Байтах
						" (Ukrainian UA)"		// readonly ascii8 * readonly Добавить_В_Конец
					);
				}

				break;
			}

			equal WM_IME_CHAR: { MessageText = (readonly ascii8 *)"WM_IME_CHAR"; break; }

			equal WM_IME_REQUEST:
			{
				MessageText = (readonly ascii8 *)"WM_IME_REQUEST";

				branch (wParam)
				{
					equal IMR_CANDIDATEWINDOW:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_CANDIDATEWINDOW"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_COMPOSITIONFONT:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_COMPOSITIONFONT"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_COMPOSITIONWINDOW:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_COMPOSITIONWINDOW"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_CONFIRMRECONVERTSTRING:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,						// ascii8 * readonly Назначение
							wParam_Buffer_Length,				// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_CONFIRMRECONVERTSTRING"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_DOCUMENTFEED:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_DOCUMENTFEED"			// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_QUERYCHARPOSITION:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_QUERYCHARPOSITION"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}

					equal IMR_RECONVERTSTRING:
					{
						Строка::Ascii_8::Добавить_В_Конец
						(
							wParam_Buffer,				// ascii8 * readonly Назначение
							wParam_Buffer_Length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
							"IMR_RECONVERTSTRING"		// readonly ascii8 * readonly Добавить_В_Конец
						);

						break;
					}
				}

				break;
			}

			equal WM_IME_KEYDOWN: { MessageText = (readonly ascii8 *)"WM_IME_KEYDOWN"; break; }
			equal WM_IME_KEYUP: { MessageText = (readonly ascii8 *)"WM_IME_KEYUP"; break; }

			equal WM_MOUSEHOVER: { MessageText = (readonly ascii8 *)"WM_MOUSEHOVER"; break; }
			equal WM_MOUSELEAVE: { MessageText = (readonly ascii8 *)"WM_MOUSELEAVE"; break; }
			equal WM_NCMOUSEHOVER: { MessageText = (readonly ascii8 *)"WM_NCMOUSEHOVER"; break; }
			equal WM_NCMOUSELEAVE: { MessageText = (readonly ascii8 *)"WM_NCMOUSELEAVE"; break; }
			equal WM_WTSSESSION_CHANGE: { MessageText = (readonly ascii8 *)"WM_WTSSESSION_CHANGE"; break; }

			equal WM_TABLET_FIRST: { MessageText = (readonly ascii8 *)"WM_TABLET_FIRST"; break; }
			equal WM_TABLET_LAST: { MessageText = (readonly ascii8 *)"WM_TABLET_LAST"; break; }

			equal WM_CUT: { MessageText = (readonly ascii8 *)"WM_CUT"; break; }
			equal WM_COPY: { MessageText = (readonly ascii8 *)"WM_COPY"; break; }
			equal WM_PASTE: { MessageText = (readonly ascii8 *)"WM_PASTE"; break; }
			equal WM_CLEAR: { MessageText = (readonly ascii8 *)"WM_CLEAR"; break; }
			equal WM_UNDO: { MessageText = (readonly ascii8 *)"WM_UNDO"; break; }
			equal WM_RENDERFORMAT: { MessageText = (readonly ascii8 *)"WM_RENDERFORMAT"; break; }
			equal WM_RENDERALLFORMATS: { MessageText = (readonly ascii8 *)"WM_RENDERALLFORMATS"; break; }
			equal WM_DESTROYCLIPBOARD: { MessageText = (readonly ascii8 *)"WM_DESTROYCLIPBOARD"; break; }
			equal WM_DRAWCLIPBOARD: { MessageText = (readonly ascii8 *)"WM_DRAWCLIPBOARD"; break; }
			equal WM_PAINTCLIPBOARD: { MessageText = (readonly ascii8 *)"WM_PAINTCLIPBOARD"; break; }
			equal WM_VSCROLLCLIPBOARD: { MessageText = (readonly ascii8 *)"WM_VSCROLLCLIPBOARD"; break; }
			equal WM_SIZECLIPBOARD: { MessageText = (readonly ascii8 *)"WM_SIZECLIPBOARD"; break; }
			equal WM_ASKCBFORMATNAME: { MessageText = (readonly ascii8 *)"WM_ASKCBFORMATNAME"; break; }
			equal WM_CHANGECBCHAIN: { MessageText = (readonly ascii8 *)"WM_CHANGECBCHAIN"; break; }
			equal WM_HSCROLLCLIPBOARD: { MessageText = (readonly ascii8 *)"WM_HSCROLLCLIPBOARD"; break; }
			equal WM_QUERYNEWPALETTE: { MessageText = (readonly ascii8 *)"WM_QUERYNEWPALETTE"; break; }
			equal WM_PALETTEISCHANGING: { MessageText = (readonly ascii8 *)"WM_PALETTEISCHANGING"; break; }
			equal WM_PALETTECHANGED: { MessageText = (readonly ascii8 *)"WM_PALETTECHANGED"; break; }
			equal WM_HOTKEY: { MessageText = (readonly ascii8 *)"WM_HOTKEY"; break; }

			equal WM_PRINT: { MessageText = (readonly ascii8 *)"WM_PRINT"; break; }
			equal WM_PRINTCLIENT: { MessageText = (readonly ascii8 *)"WM_PRINTCLIENT"; break; }

			equal WM_APPCOMMAND: { MessageText = (readonly ascii8 *)"WM_APPCOMMAND"; break; }

			equal WM_THEMECHANGED: { MessageText = (readonly ascii8 *)"WM_THEMECHANGED"; break; }

			equal WM_CLIPBOARDUPDATE: { MessageText = (readonly ascii8 *)"WM_CLIPBOARDUPDATE"; break; }

			equal EM_GETSEL: { MessageText = (readonly ascii8 *)"EM_GETSEL"; break; }
			equal EM_SETSEL: { MessageText = (readonly ascii8 *)"EM_SETSEL"; break; }
			equal EM_GETRECT: { MessageText = (readonly ascii8 *)"EM_GETFramework::RECT"; break; }
			equal EM_SETRECT: { MessageText = (readonly ascii8 *)"EM_SETFramework::RECT"; break; }
			equal EM_SETRECTNP: { MessageText = (readonly ascii8 *)"EM_SETFramework::RECTNP"; break; }
			equal EM_SCROLL: { MessageText = (readonly ascii8 *)"EM_SCROLL"; break; }
			equal EM_LINESCROLL: { MessageText = (readonly ascii8 *)"EM_LINESCROLL"; break; }
			equal EM_SCROLLCARET: { MessageText = (readonly ascii8 *)"EM_SCROLLCARET"; break; }
			equal EM_GETMODIFY: { MessageText = (readonly ascii8 *)"EM_GETMODIFY"; break; }
			equal EM_SETMODIFY: { MessageText = (readonly ascii8 *)"EM_SETMODIFY"; break; }
			equal EM_GETLINECOUNT: { MessageText = (readonly ascii8 *)"EM_GETLINECOUNT"; break; }
			equal EM_LINEINDEX: { MessageText = (readonly ascii8 *)"EM_LINEINDEX"; break; }
			equal EM_SETHANDLE: { MessageText = (readonly ascii8 *)"EM_SETHANDLE"; break; }
			equal EM_GETHANDLE: { MessageText = (readonly ascii8 *)"EM_GETHANDLE"; break; }
			equal EM_GETTHUMB: { MessageText = (readonly ascii8 *)"EM_GETTHUMB"; break; }
			equal EM_LINELENGTH: { MessageText = (readonly ascii8 *)"EM_LINELENGTH"; break; }
			equal EM_REPLACESEL: { MessageText = (readonly ascii8 *)"EM_REPLACESEL"; break; }
			equal EM_GETLINE: { MessageText = (readonly ascii8 *)"EM_GETLINE"; break; }
			equal EM_CANUNDO: { MessageText = (readonly ascii8 *)"EM_CANUNDO"; break; }
			equal EM_UNDO: { MessageText = (readonly ascii8 *)"EM_UNDO"; break; }
			equal EM_FMTLINES: { MessageText = (readonly ascii8 *)"EM_FMTLINES"; break; }
			equal EM_LINEFROMCHAR: { MessageText = (readonly ascii8 *)"EM_LINEFROMCHAR"; break; }
			equal EM_SETTABSTOPS: { MessageText = (readonly ascii8 *)"EM_SETTABSTOPS"; break; }
			equal EM_SETPASSWORDCHAR: { MessageText = (readonly ascii8 *)"EM_SETPASSWORDCHAR"; break; }
			equal EM_EMPTYUNDOBUFFER: { MessageText = (readonly ascii8 *)"EM_EMPTYUNDOBUFFER"; break; }
			equal EM_GETFIRSTVISIBLELINE: { MessageText = (readonly ascii8 *)"EM_GETFIRSTVISIBLELINE"; break; }
			equal EM_SETREADONLY: { MessageText = (readonly ascii8 *)"EM_SETREADONLY"; break; }
			equal EM_SETWORDBREAKPROC: { MessageText = (readonly ascii8 *)"EM_SETWORDBREAKPROC"; break; }
			equal EM_GETWORDBREAKPROC: { MessageText = (readonly ascii8 *)"EM_GETWORDBREAKPROC"; break; }
			equal EM_GETPASSWORDCHAR: { MessageText = (readonly ascii8 *)"EM_GETPASSWORDCHAR"; break; }
			equal EM_SETMARGINS: { MessageText = (readonly ascii8 *)"EM_SETMARGINS"; break; }
			equal EM_GETMARGINS: { MessageText = (readonly ascii8 *)"EM_GETMARGINS"; break; }
			equal EM_SETLIMITTEXT: { MessageText = (readonly ascii8 *)"EM_SETLIMITTEXT"; break; }
			equal EM_GETLIMITTEXT: { MessageText = (readonly ascii8 *)"EM_GETLIMITTEXT"; break; }
			equal EM_POSFROMCHAR: { MessageText = (readonly ascii8 *)"EM_POSFROMCHAR"; break; }
			equal EM_CHARFROMPOS: { MessageText = (readonly ascii8 *)"EM_CHARFROMPOS"; break; }
			equal EM_SETIMESTATUS: { MessageText = (readonly ascii8 *)"EM_SETIMESTATUS"; break; }
			equal EM_GETIMESTATUS: { MessageText = (readonly ascii8 *)"EM_GETIMESTATUS"; break; }
		}

		Строка::Ascii_8::Добавить_В_Конец
		(
			(ascii8 *)buffer,		// ascii8 * readonly Назначение
			buffer_length,			// readonly uint Длина_Буфера_Назначения_В_Байтах
			"; Message = "			// readonly ascii8 * readonly Добавить_В_Конец
		);

		if (MessageText)
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				MessageText		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}
		else
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				Message_0x_Buffer		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}

		Строка::Ascii_8::Добавить_В_Конец
		(
			buffer,			// ascii8 * readonly Назначение
			buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
			"; wParam = "		// readonly ascii8 * readonly Добавить_В_Конец
		);




		if (Строка::Ascii_8::Длина_В_Байтах(wParam_Buffer))
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				wParam_Buffer		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}
		else
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				wParam_0x_Buffer		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}

		Строка::Ascii_8::Добавить_В_Конец
		(
			buffer,			// ascii8 * readonly Назначение
			buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
			"; lParam = "		// readonly ascii8 * readonly Добавить_В_Конец
		);




		if (Строка::Ascii_8::Длина_В_Байтах(lParamBuffer))
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				lParamBuffer		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}
		else
		{
			Строка::Ascii_8::Добавить_В_Конец
			(
				buffer,			// ascii8 * readonly Назначение
				buffer_length,		// readonly uint Длина_Буфера_Назначения_В_Байтах
				lParam_0x_Buffer		// readonly ascii8 * readonly Добавить_В_Конец
			);
		}




		Журнал::Запись(buffer);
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
