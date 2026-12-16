#define _CRT_SECURE_NO_WARNINGS




namespace
Фреймворк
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




namespace
Окно
{
	static
	bool
	Инициализировано =
	false;




	static
	Фреймворк::HFONT
	Стандартный_Шрифт =
	null;




	#pragma comment(lib, "comctl32.lib")




	static
	proc
	Инициализировать_Если_Это_Ещё_Не_Сделано()
	{
		if (Инициализировано == true)
		{
			return;
		}




		Фреймворк::INITCOMMONCONTROLSEX Init_Common_Controls_Ex;

		Init_Common_Controls_Ex.dwSize = length(Фреймворк::INITCOMMONCONTROLSEX);

		Init_Common_Controls_Ex.dwICC = ICC_PROGRESS_CLASS;




		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::InitCommonControlsEx(&Init_Common_Controls_Ex);




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в InitCommonControlsEx()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Стандартный_Шрифт =
		Фреймворк::CreateFontW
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
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateFontW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Инициализировано = true;
	}




	proc
	Установить_Положение(Фреймворк::HWND window, readonly uint32 x, readonly uint32 y)
	{
		if (!Фреймворк::SetWindowPos(window, Фреймворк::HWND(0), x, y, 0, 0, SWP_NOOWNERZORDER | SWP_NOSIZE))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Установить_Размер(Фреймворк::HWND window, readonly uint32 width, readonly uint32 height)
	{
		if (!Фреймворк::SetWindowPos(window, Фреймворк::HWND(0), 0, 0, width, height, SWP_NOOWNERZORDER | SWP_NOMOVE))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Установить_Положение_И_Размер(Фреймворк::HWND window, readonly uint32 x, readonly uint32 y, readonly uint32 width, readonly uint32 height)
	{
		if (!Фреймворк::SetWindowPos(window, Фреймворк::HWND(0), x, y, width, height, SWP_NOOWNERZORDER))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetWindowPos()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	get_screen_rectangle(Фреймворк::RECT * rectangle)
	{
		Фреймворк::HWND screen = Фреймворк::GetDesktopWindow();

		if (screen == null)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetDesktopWindow()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (!GetWindowRect(screen, rectangle))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetWindowRect()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	get_client_rectangle(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle)
	{
		if (!GetClientRect(window, rectangle))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetClientRect()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	get_window_rectangle(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle)
	{
		if (!GetWindowRect(window, rectangle))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetWindowRect()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Поместить_В_Центре_Экрана(Фреймворк::HWND window)
	{
		Фреймворк::RECT screen_rectangle;

		get_screen_rectangle(&screen_rectangle);




		Фреймворк::RECT window_rectangle;

		get_window_rectangle(window, &window_rectangle);




		uint32 x = (screen_rectangle.right - screen_rectangle.left) / 2 - (window_rectangle.right - window_rectangle.left) / 2;

		uint32 y = (screen_rectangle.bottom - screen_rectangle.top) / 2 - (window_rectangle.bottom - window_rectangle.top) / 2;




		Установить_Положение(window, x, y);
	}




	Фреймворк::HWND
	Создать_Static(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent, readonly uni_16_le * text)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Фреймворк::HWND
		Результат =
		CreateWindowExW(0, L"STATIC", text, WS_CHILD, 0, 0, 0, 0, parent, nullptr, Описатель_Экземпляра_Приложения, nullptr);




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Результат;
	}




	Фреймворк::HWND
	Создать_Button(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent, readonly uni_16_le * text, readonly uint16 id)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Фреймворк::HWND
		Результат =
		Фреймворк::CreateWindowExW(0, L"BUTTON", text, WS_CHILD | BS_FLAT, 0, 0, 0, 0, parent, (Фреймворк::HMENU)id, Описатель_Экземпляра_Приложения, nullptr);




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Результат;
	}




	Фреймворк::HWND
	Создать_Progress(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Фреймворк::HWND
		Результат =
		CreateWindowExW(0, PROGRESS_CLASS, L"", WS_CHILD, 0, 0, 0, 0, parent, nullptr, Описатель_Экземпляра_Приложения, nullptr);




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Результат;
	}




	Фреймворк::HWND
	Создать_Окно(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly uni_16_le * class_name, readonly uni_16_le * text, uint32 style)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Фреймворк::HWND
		Результат =
		CreateWindowExW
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




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Результат;
	}




	static
	Фреймворк::BOOL
	CALLBACK
	set_standard_font(Фреймворк::HWND child, Фреймворк::LPARAM lParam)
	{
		if (Стандартный_Шрифт != null)
		{
			Фреймворк::SendMessageW(child, WM_SETFONT, (Фреймворк::WPARAM)Стандартный_Шрифт, TRUE);
		}

		return
		TRUE;
	}




	proc
	Установить_Стандартный_Шрифт(Фреймворк::HWND window)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		if (!EnumChildWindows(window, set_standard_font, 0))
		{
			// There are no child windows
			if (Фреймворк::GetLastError() == 0)
			{
				return;
			}




			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в EnumChildWindows()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	window_show(Фреймворк::HWND window, int show)
	{
		ShowWindow(window, show);

		if (!UpdateWindow(window))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в UpdateWindow()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	bool
	Закрыть(Фреймворк::HWND window)
	{
		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(window, WM_CLOSE, 0, 0);




		if (!Результат)
		{
			return true;
		}




		return
		false;
	}




	bool
	combo_box_clear(Фреймворк::HWND combo_box)
	{
		Фреймворк::SendMessageW(combo_box, CB_RESETCONTENT, 0, 0);
		return
		true;
	}




	proc
	combo_box_add(Фреймворк::HWND combo_box, readonly uni_16_le * string, readonly uint32 value)
	{
		Фреймворк::LRESULT
		index =
		Фреймворк::SendMessageW(combo_box, CB_ADDSTRING, 0, (Фреймворк::LPARAM)string);




		if (index == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_ADDSTRING)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(combo_box, CB_SETITEMDATA, (Фреймворк::WPARAM)index, (Фреймворк::LPARAM)value);




		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_SETITEMDATA)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	uint32
	combo_box_count(Фреймворк::HWND combo_box)
	{
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(combo_box, CB_GETCOUNT, 0, 0);




		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETCOUNT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		(uint32)Результат;
	}




	static
	uint32
	combo_box_get_value(Фреймворк::HWND combo_box, readonly uint32 index)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(combo_box, CB_GETITEMDATA, (Фреймворк::WPARAM)index, 0);

		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETITEMDATA)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		(uint32)Результат;
	}




	bool
	combo_box_get_current_value(Фреймворк::HWND combo_box, uint32 * value)
	{
		int32 index = combo_box_get_current_index(combo_box);

		if (index < 0) return false;




		*value = combo_box_get_value(combo_box, index);

		return
		true;
	}




	proc
	combo_box_set_current_value(Фреймворк::HWND combo_box, readonly uint32 value)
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
	combo_box_get_current_string(Фреймворк::HWND combo_box, uni_16_le * string, readonly uint string_buffer_length)
	{
		if (string_buffer_length == 0)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"string_buffer_length == 0";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		string[0] = 0;




		int32 index = combo_box_get_current_index(combo_box);

		if (index < 0) return;




		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(combo_box, CB_GETLBTEXTLEN, (Фреймворк::WPARAM)index, 0);




		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXTLEN)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (string_buffer_length < (uint)(Результат + 1))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"String buffer is not enough";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Результат = Фреймворк::SendMessageW(combo_box, CB_GETLBTEXT, (Фреймворк::WPARAM)index, (Фреймворк::LPARAM)string);

		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		string[string_buffer_length - 1] = 0;
	}




	proc
	combo_box_set_current_string(Фреймворк::HWND combo_box, readonly uni_16_le * string)
	{
		Фреймворк::LRESULT index = Фреймворк::SendMessageW(combo_box, CB_FINDSTRINGEXACT, (Фреймворк::WPARAM)(-1), (Фреймворк::LPARAM)string);

		if (index == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_FINDSTRINGEXACT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		combo_box_set_current_index(combo_box, (int32)index);
	}




	int32
	combo_box_get_current_index(Фреймворк::HWND combo_box)
	{
		return
		(int32)Фреймворк::SendMessageW(combo_box, CB_GETCURSEL, 0, 0);
	}




	proc
	combo_box_set_current_index(Фреймворк::HWND combo_box, readonly int32 index)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(combo_box, CB_SETCURSEL, (Фреймворк::WPARAM)index, 0);

		if (Результат == CB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(CB_SETCURSEL)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	combo_box_remove_value(Фреймворк::HWND combo_box, readonly uint32 value)
	{
		uint32 count = combo_box_count(combo_box);

		for (uint32 index = 0; index < count; index++)
		{
			uint32 current_value = combo_box_get_value(combo_box, index);

			if (current_value == value)
			{
				Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(combo_box, CB_DELETESTRING, (Фреймворк::WPARAM)index, 0);

				if (Результат == CB_ERR)
				{
					Окно::Исключение Исключение;

					Исключение.Сообщение = L"Ошибка в SendMessageW(CB_DELETESTRING)";

					Исключение.GetLastError = Фреймворк::GetLastError();

					Исключение.Файл = __FILEW__;

					Исключение.Номер_Строки = __LINE__;

					throw Исключение;
				}




				break;
			}
		}
	}




	proc
	list_box_clear(Фреймворк::HWND list_box)
	{
		Фреймворк::SendMessageW(list_box, LB_RESETCONTENT, 0, 0);
	}




	proc
	list_box_add(Фреймворк::HWND list_box, readonly uni_16_le * string, readonly uint32 value)
	{
		Фреймворк::LRESULT index = Фреймворк::SendMessageW(list_box, LB_ADDSTRING, 0, (Фреймворк::LPARAM)string);

		if (index == LB_ERR || index == LB_ERRSPACE)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_ADDSTRING)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_SETITEMDATA, (Фреймворк::WPARAM)index, (Фреймворк::LPARAM)value);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_SETITEMDATA)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	list_box_remove_index(Фреймворк::HWND list_box, readonly uint32 index)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_DELETESTRING, (Фреймворк::WPARAM)index, 0);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_DELETESTRING)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	int32
	list_box_get_current_index(Фреймворк::HWND list_box)
	{
		return
		(int32)Фреймворк::SendMessageW(list_box, LB_GETCURSEL, 0, 0);
	}




	proc
	list_box_set_current_index(Фреймворк::HWND list_box, readonly int32 index)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_SETCURSEL, (Фреймворк::WPARAM)index, 0);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_SETCURSEL)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	static
	uint32
	list_box_get_value(Фреймворк::HWND list_box, readonly uint32 index)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_GETITEMDATA, (Фреймворк::WPARAM)index, 0);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETITEMDATA)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		(uint32)Результат;
	}




	bool
	list_box_get_current_value(Фреймворк::HWND list_box, uint32 * value)
	{
		int32 index = list_box_get_current_index(list_box);

		if (index < 0) return false;




		*value = list_box_get_value(list_box, index);

		return
		true;
	}




	bool
	list_box_get_current_string(Фреймворк::HWND list_box, uni_16_le * string, readonly uint string_buffer_length)
	{
		int32 index = list_box_get_current_index(list_box);

		if(index < 0) return false;




		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_GETTEXTLEN, (Фреймворк::WPARAM)index, 0);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXTLEN)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		if (string_buffer_length < (uint)(Результат + 1))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"String buffer is not enough";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Результат = Фреймворк::SendMessageW(list_box, LB_GETTEXT, (Фреймворк::WPARAM)index, (Фреймворк::LPARAM)string);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		string[string_buffer_length - 1] = 0;

		return
		true;
	}




	uint32
	list_box_count(Фреймворк::HWND list_box)
	{
		Фреймворк::LRESULT Результат = Фреймворк::SendMessageW(list_box, LB_GETCOUNT, 0, 0);

		if (Результат == LB_ERR)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETCOUNT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		(uint32)Результат;
	}




	proc
	Получить_Текст(readonly Фреймворк::HWND window, uni_16_le * readonly buffer, readonly uint buffer_length)
	{
		if (buffer_length == 0)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"buffer_length == 0";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(window, WM_GETTEXT, (Фреймворк::WPARAM)buffer_length, (Фреймворк::LPARAM)buffer);

		if (Результат < 0)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(WM_GETTEXT)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uint[0] = Результат;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		buffer[buffer_length - 1] = 0;
	}




	proc
	Установить_Текст(readonly Фреймворк::HWND window, readonly uni_16_le * readonly string)
	{
		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW(window, WM_SETTEXT, 0, (Фреймворк::LPARAM)string);




		if (Результат == TRUE)
		{
			return;
		}




		Окно::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в SendMessageW(WM_SETTEXT)";

		Исключение.GetLastError = Фреймворк::GetLastError();

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	window_enable(Фреймворк::HWND window, readonly bool Состояние)
	{
		EnableWindow(window, Состояние);
	}




	proc
	edit_set_text_limit(Фреймворк::HWND edit, readonly uint32 limit)
	{
		Фреймворк::SendMessageW(edit, EM_SETLIMITTEXT, (Фреймворк::WPARAM)limit, 0);
	}




	proc
	Установить_Текст_Элемента_Диалога(Фреймворк::HWND Описатель_Диалога, int id, readonly uni_16_le * string)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetDlgItemTextW
		(
			Описатель_Диалога,		// [in] HWND   hDlg
			id,						// [in] int    nIDDlgItem
			string					// [in] LPCSTR lpString
		);




		if (!Результат)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SetDlgItemTextW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	/// <remarks>
	/// Функция помещена в конец по той причине, что отменяет определение макроса length -
	/// возникает конфликт с именем поля length.
	/// </remarks>
	bool
	get_window_normal_placement(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle)
	{
		Фреймворк::WINDOWPLACEMENT Структура;




		#ifdef length
			#undef length
		#endif

		Структура.length = sizeof(Фреймворк::WINDOWPLACEMENT);




		if (!Фреймворк::GetWindowPlacement(window, &Структура))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetWindowPlacement()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		rectangle->top = Структура.rcNormalPosition.top;

		rectangle->bottom = Структура.rcNormalPosition.bottom;

		rectangle->left = Структура.rcNormalPosition.left;

		rectangle->right = Структура.rcNormalPosition.right;




		return
		true;
	}
}
