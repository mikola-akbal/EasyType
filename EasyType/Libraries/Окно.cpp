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




		Фреймворк::INITCOMMONCONTROLSEX
		Init_Common_Controls_Ex;

		Init_Common_Controls_Ex.dwSize =
		length(Фреймворк::INITCOMMONCONTROLSEX);

		Init_Common_Controls_Ex.dwICC =
		ICC_PROGRESS_CLASS;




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




		Инициализировано =
		true;
	}




	proc
	Установить_Положение
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y
	)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetWindowPos
		(
			(Фреймворк::HWND)Описатель,
			(Фреймворк::HWND)null,
			x,
			y,
			0,
			0,
			SWP_NOOWNERZORDER | SWP_NOSIZE
		);

		if (!Результат)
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
	Установить_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 Ширина,
		readonly uint32 Высота
	)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetWindowPos
		(
			(Фреймворк::HWND)Описатель,
			(Фреймворк::HWND)null,
			0,
			0,
			Ширина,
			Высота,
			SWP_NOOWNERZORDER | SWP_NOMOVE
		);

		if (!Результат)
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
	Установить_Положение_И_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y,
		readonly uint32 Ширина,
		readonly uint32 Высота
	)
	{
		readonly
		Фреймворк::BOOL
		Результат =
		Фреймворк::SetWindowPos
		(
			(Фреймворк::HWND)Описатель,
			(Фреймворк::HWND)null,
			x,
			y,
			Ширина,
			Высота,
			SWP_NOOWNERZORDER
		);

		if (!Результат)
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
	Установить_Большую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	)
	{
		Фреймворк::SendMessageW
		(
			(Фреймворк::HWND)Описатель,
			WM_SETICON,
			ICON_BIG,
			(Фреймворк::LPARAM)Иконка
		);

		// WM_SETICON об ошибках не сообщает
		// Только лишь возвращает HICON предыдущей иконки
	}




	proc
	Установить_Маленькую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	)
	{
		Фреймворк::SendMessageW
		(
			(Фреймворк::HWND)Описатель,
			WM_SETICON,
			ICON_SMALL,
			(Фреймворк::LPARAM)Иконка
		);

		// WM_SETICON об ошибках не сообщает
		// Только лишь возвращает HICON предыдущей иконки
	}




	proc
	Получить_Прямоугольник_Экрана(Фреймворк::RECT * readonly Прямоугольник)
	{
		readonly
		Окно::Описатель
		Экран =
		Фреймворк::GetDesktopWindow();

		if (Экран == null)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetDesktopWindow()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (!GetWindowRect((Фреймворк::HWND)Экран, Прямоугольник))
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
	Получить_Прямоугольник_Клиентской_Области
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	)
	{
		if (!GetClientRect((Фреймворк::HWND)Описатель, Прямоугольник))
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
	Получить_Прямоугольник
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	)
	{
		if (!GetWindowRect((Фреймворк::HWND)Описатель, Прямоугольник))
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
	Поместить_В_Центре_Экрана(readonly Окно::Описатель Описатель)
	{
		Фреймворк::RECT
		Экран_Прямоугольник;

		Получить_Прямоугольник_Экрана(&Экран_Прямоугольник);




		Фреймворк::RECT
		window_Прямоугольник;

		Получить_Прямоугольник(Описатель, &window_Прямоугольник);




		uint32
		x =
		(Экран_Прямоугольник.right - Экран_Прямоугольник.left) / 2 - (window_Прямоугольник.right - window_Прямоугольник.left) / 2;

		uint32
		y =
		(Экран_Прямоугольник.bottom - Экран_Прямоугольник.top) / 2 - (window_Прямоугольник.bottom - window_Прямоугольник.top) / 2;




		Установить_Положение(Описатель, x, y);
	}




	Окно::Описатель
	Создать_Static
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * Текст
	)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Окно::Описатель
		Результат =
		CreateWindowExW
		(
			0,
			L"STATIC",
			Текст,
			WS_CHILD,
			0,
			0,
			0,
			0,
			(Фреймворк::HWND)Родитель,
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




	Окно::Описатель
	Создать_Button
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * Текст,
		readonly uint16 Id
	)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Окно::Описатель
		Результат =
		Фреймворк::CreateWindowExW
		(
			0,
			L"BUTTON",
			Текст,
			WS_CHILD | BS_FLAT,
			0,
			0,
			0,
			0,
			(Фреймворк::HWND)Родитель,
			(Фреймворк::HMENU)Id,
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




	Окно::Описатель
	Создать_Progress
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель
	)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Окно::Описатель
		Результат =
		CreateWindowExW
		(
			0,
			PROGRESS_CLASS,
			L"",
			WS_CHILD,
			0,
			0,
			0,
			0,
			(Фреймворк::HWND)Родитель,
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




	Окно::Описатель
	Создать
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly uni_16_le * Имя_Класса,
		readonly uni_16_le * Текст,
		readonly uint32 Стиль
	)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		readonly
		Окно::Описатель
		Результат =
		CreateWindowExW
		(
			0,
			Имя_Класса,
			Текст,
			Стиль,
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
	Установить_Стандартный_Шрифт
	(
		readonly Фреймворк::HWND Дитя,
		readonly Фреймворк::LPARAM lParam
	)
	{
		if (Стандартный_Шрифт != null)
		{
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Дитя,
				WM_SETFONT,
				(Фреймворк::WPARAM)Стандартный_Шрифт,
				TRUE
			);
		}




		return
		TRUE;
	}




	proc
	Установить_Стандартный_Шрифт(readonly Окно::Описатель Описатель)
	{
		Инициализировать_Если_Это_Ещё_Не_Сделано();




		if (!Фреймворк::EnumChildWindows((Фреймворк::HWND)Описатель, Установить_Стандартный_Шрифт, 0))
		{
			// There are no Дитя windows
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
	Показать
	(
		readonly Окно::Описатель Описатель,
		readonly int show
	)
	{
		Фреймворк::ShowWindow((Фреймворк::HWND)Описатель, show);

		if (!Фреймворк::UpdateWindow((Фреймворк::HWND)Описатель))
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
	Закрыть(readonly Окно::Описатель Описатель)
	{
		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			(Фреймворк::HWND)Описатель,
			WM_CLOSE,
			0,
			0
		);




		if (!Результат)
		{
			return
			true;
		}




		return
		false;
	}




	namespace
	Combo_Box
	{
		bool
		Очистить(readonly Окно::Описатель Combo_Box)
		{
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_RESETCONTENT,
				0,
				0
			);




			return
			true;
		}




		proc
		Добавить
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * Строка,
			readonly uint32 Значение
		)
		{
			readonly
			Фреймворк::LRESULT
			Индекс =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_ADDSTRING,
				0,
				(Фреймворк::LPARAM)Строка
			);




			if (Индекс == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_ADDSTRING)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Индекс;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_SETITEMDATA,
				(Фреймворк::WPARAM)Индекс,
				(Фреймворк::LPARAM)Значение
			);




			if (Результат == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_SETITEMDATA)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		uint32
		Получить_Количество(readonly Окно::Описатель Combo_Box)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_GETCOUNT,
				0,
				0
			);




			if (Результат == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETCOUNT)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			(uint32)
			Результат;
		}




		static
		uint
		Получить_Значение
		(
			readonly Окно::Описатель Combo_Box,
			readonly uint32 Индекс
		)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_GETITEMDATA,
				(Фреймворк::WPARAM)Индекс,
				0
			);




			if (Результат == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETITEMDATA)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			(uint)
			Результат;
		}




		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			uint * readonly Значение
		)
		{
			if (Значение == null)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Значение == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			int32
			Индекс =
			Получить_Текущий_Индекс(Combo_Box);

			if (Индекс < 0)
			{
				return
				false;
			}




			*Значение =
			Combo_Box::Получить_Значение(Combo_Box, Индекс);




			return
			true;
		}




		proc
		Установить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			readonly uint32 Значение
		)
		{
			readonly
			uint32
			Количество =
			Получить_Количество(Combo_Box);




			for (uint32 Индекс = 0; Индекс < Количество; Индекс++)
			{
				readonly
				uint
				Текущее_Значение =
				Combo_Box::Получить_Значение(Combo_Box, Индекс);

				if (Текущее_Значение == Значение)
				{
					Установить_Текущий_Индекс(Combo_Box, Индекс);

					break;
				}
			}
		}




		proc
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		)
		{
			if (Буфер == null)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Буфер == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Длина_Буфера_В_Символах == 0)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Длина_Буфера_В_Символах == 0";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Буфер[0] = 0;




			readonly
			int32
			Индекс =
			Получить_Текущий_Индекс(Combo_Box);

			if (Индекс < 0)
			{
				return;
			}




			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_GETLBTEXTLEN,
				(Фреймворк::WPARAM)Индекс,
				0
			);




			if (Результат == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXTLEN)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Длина_Буфера_В_Символах < (uint)(Результат + 1))
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Длина_Буфера_В_Символах < (uint)(Результат + 1)";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_GETLBTEXT,
				(Фреймворк::WPARAM)Индекс,
				(Фреймворк::LPARAM)Буфер
			);

			if (Результат == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_GETLBTEXT)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Буфер[Длина_Буфера_В_Символах - 1] = 0;
		}




		proc
		Установить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * readonly Строка
		)
		{
			readonly
			Фреймворк::LRESULT
			Индекс =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_FINDSTRINGEXACT,
				(Фреймворк::WPARAM)(-1),
				(Фреймворк::LPARAM)Строка
			);

			if (Индекс == CB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(CB_FINDSTRINGEXACT)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Установить_Текущий_Индекс(Combo_Box, (int32)Индекс);
		}




		int32
		Получить_Текущий_Индекс(readonly Окно::Описатель Combo_Box)
		{
			return
			(int32)
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_GETCURSEL,
				0,
				0
			);
		}




		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель Combo_Box,
			readonly int32 Индекс
		)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Combo_Box,
				CB_SETCURSEL,
				(Фреймворк::WPARAM)Индекс,
				0
			);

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
		Удалить_Значение
		(
			readonly Окно::Описатель Combo_Box,
			readonly uint32 Значение
		)
		{
			readonly
			uint32
			Количество =
			Получить_Количество(Combo_Box);

			for (uint32 Индекс = 0; Индекс < Количество; Индекс++)
			{
				readonly
				uint
				Текущее_Значение =
				Combo_Box::Получить_Значение(Combo_Box, Индекс);

				if (Текущее_Значение == Значение)
				{
					readonly
					Фреймворк::LRESULT
					Результат =
					Фреймворк::SendMessageW
					(
						(Фреймворк::HWND)Combo_Box,
						CB_DELETESTRING,
						(Фреймворк::WPARAM)Индекс,
						0
					);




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
	}




	namespace
	List_Box
	{
		proc
		Очистить(readonly Окно::Описатель List_Box)
		{
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_RESETCONTENT,
				0,
				0
			);
		}




		proc
		Добавить
		(
			readonly Окно::Описатель List_Box,
			readonly uni_16_le * readonly Строка,
			readonly uint32 Значение
		)
		{
			readonly
			Фреймворк::LRESULT
			Индекс =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_ADDSTRING,
				0,
				(Фреймворк::LPARAM)Строка
			);

			if (Индекс == LB_ERR || Индекс == LB_ERRSPACE)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_ADDSTRING)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_SETITEMDATA,
				(Фреймворк::WPARAM)Индекс,
				(Фреймворк::LPARAM)Значение
			);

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
		Удалить_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly uint32 Индекс
		)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_DELETESTRING,
				(Фреймворк::WPARAM)Индекс,
				0
			);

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
		Получить_Текущий_Индекс(readonly Окно::Описатель List_Box)
		{
			return
			(int32)
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_GETCURSEL,
				0,
				0
			);
		}




		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly int32 Индекс
		)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_SETCURSEL,
				(Фреймворк::WPARAM)Индекс,
				0
			);

			if (Результат == LB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_SETCURSEL)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		static
		uint
		Получить_Значение
		(
			readonly Окно::Описатель List_Box,
			readonly uint32 Индекс
		)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_GETITEMDATA,
				(Фреймворк::WPARAM)Индекс,
				0
			);

			if (Результат == LB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETITEMDATA)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			(uint)
			Результат;
		}




		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель List_Box,
			uint * readonly Значение
		)
		{
			readonly
			int32
			Индекс =
			List_Box::Получить_Текущий_Индекс(List_Box);

			if (Индекс < 0)
			{
				return
				false;
			}




			*Значение =
			List_Box::Получить_Значение(List_Box, Индекс);




			return
			true;
		}




		bool
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель List_Box,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		)
		{
			readonly
			int32
			Индекс =
			List_Box::Получить_Текущий_Индекс(List_Box);

			if (Индекс < 0)
			{
				return false;
			}




			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_GETTEXTLEN,
				(Фреймворк::WPARAM)Индекс,
				0
			);

			if (Результат == LB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXTLEN)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			if (Длина_Буфера_В_Символах < (uint)(Результат + 1))
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Длина_Буфера_В_Символах < (uint)(Результат + 1)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Длина_Буфера_В_Символах;

				Исключение.Параметры_Uint[1] = (uint)(Результат + 1);

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,
				LB_GETTEXT,
				(Фреймворк::WPARAM)Индекс,
				(Фреймворк::LPARAM)Буфер
			);

			if (Результат == LB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETTEXT)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Параметры_Uint[1] = Индекс;

				Исключение.Параметры_Указатели[0] = Буфер;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			return
			true;
		}




		uint
		Получить_Количество(readonly Окно::Описатель List_Box)
		{
			readonly
			Фреймворк::LRESULT
			Результат =
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)List_Box,		// _In_ HWND hWnd
				LB_GETCOUNT,					// _In_ UINT Msg
				0,								// _In_ WPARAM wParam
				0								// _In_ LPARAM lParam
			);

			if (Результат == LB_ERR)
			{
				Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SendMessageW(LB_GETCOUNT)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			(uint)
			Результат;
		}
	}




	proc
	Получить_Текст
	(
		readonly Окно::Описатель Описатель,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	)
	{
		if (Буфер == null)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Буфер == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Длина_Буфера_В_Символах == 0)
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Длина_Буфера_В_Символах == 0";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			(Фреймворк::HWND)Описатель,
			WM_GETTEXT,
			(Фреймворк::WPARAM)Длина_Буфера_В_Символах,
			(Фреймворк::LPARAM)Буфер
		);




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




		Буфер[Длина_Буфера_В_Символах - 1] = 0;
	}




	proc
	Установить_Текст
	(
		readonly Окно::Описатель Описатель,
		readonly uni_16_le * readonly Строка
	)
	{
		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			(Фреймворк::HWND)Описатель,
			WM_SETTEXT,
			0,
			(Фреймворк::LPARAM)Строка
		);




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
	Enable
	(
		readonly Окно::Описатель Описатель,
		readonly bool Состояние
	)
	{
		Фреймворк::EnableWindow((Фреймворк::HWND)Описатель, Состояние);
	}




	namespace
	Edit
	{
		proc
		Установить_Максимальную_Длину_Текста
		(
			Окно::Описатель Edit,
			readonly uint32 Максимальная_Длина_Текста
		)
		{
			Фреймворк::SendMessageW
			(
				(Фреймворк::HWND)Edit,
				EM_SETLIMITTEXT,
				(Фреймворк::WPARAM)Максимальная_Длина_Текста,
				0
			);
		}
	}




	namespace
	Диалог
	{
		proc
		Установить_Текст_Элемента
		(
			readonly Окно::Описатель Описатель_Диалога,
			readonly int Id,
			readonly uni_16_le * readonly Строка
		)
		{
			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::SetDlgItemTextW
			(
				(Фреймворк::HWND)Описатель_Диалога,		// [in] HWND   hDlg
				Id,										// [in] int    nIDDlgItem
				Строка									// [in] LPCSTR lpString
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
	}




	/// <remarks>
	/// Функция помещена в конец по той причине, что отменяет определение макроса length -
	/// возникает конфликт с именем поля length.
	/// </remarks>
	bool
	Получить_Нормальное_Положение
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	)
	{
		Фреймворк::WINDOWPLACEMENT
		Структура;




		#ifdef length
			#undef length
		#endif

		Структура.length =
		sizeof(Фреймворк::WINDOWPLACEMENT);




		if (!Фреймворк::GetWindowPlacement((Фреймворк::HWND)Описатель, &Структура))
		{
			Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetWindowPlacement()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Прямоугольник->top =
		Структура.rcNormalPosition.top;

		Прямоугольник->bottom =
		Структура.rcNormalPosition.bottom;

		Прямоугольник->left =
		Структура.rcNormalPosition.left;

		Прямоугольник->right =
		Структура.rcNormalPosition.right;




		return
		true;
	}
}
