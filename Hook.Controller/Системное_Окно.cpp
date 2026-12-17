namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Исключение.h"
#include "Libraries\Строка.h"
#include "Libraries\Память.h"
#include "Libraries\Журнал.h"




#include "..\Коммуникация\Коммуникация.h"




#include "Hook.Controller.h"
#include "Системное_Окно.h"
#include "Хуки.h"




namespace
Системное_Окно
{
	/// <summary>
	/// Знак, показывающий, что системное окно создано
	/// </summary>
	static
	bool
	Создано =
	false;




	/// <summary>
	/// Описатель системного окна
	/// </summary>
	static
	Фреймворк::HWND
	Описатель =
	null;




	static
	Фреймворк::LRESULT
	CALLBACK
	Оконная_Процедура
	(
		Фреймворк::HWND hWnd,
		Фреймворк::UINT Message,
		Фреймворк::WPARAM wParam,
		Фреймворк::LPARAM lParam
	)
	{
		switch (Message)
		{
			case
			Коммуникация::Хук_Контроллеры::Сообщение_Установить_Хуки:
			{
				try
				{
					Хуки::Установить();

					return 0;
				}
				catch (readonly Исключение & Исключение)
				{
					Журнал::Запись_Исключение(&Исключение);

					// Съедаем исключение

					return 1;
				}
				catch (...)
				{
					Журнал::Запись(L"Исключение ...");

					Журнал::Запись(L"Файл = ", __FILEW__);

					Журнал::Запись(L"Номер строки = ", __LINE__);

					// Съедаем исключение

					return 1;
				}
			}




			case
			Коммуникация::Хук_Контроллеры::Сообщение_Убрать_Хуки:
			{
				try
				{
					Хуки::Убрать();

					return 0;
				}
				catch (readonly Исключение & Исключение)
				{
					Журнал::Запись_Исключение(&Исключение);

					// Съедаем исключение

					return 1;
				}
				catch (...)
				{
					Журнал::Запись(L"Исключение ...");

					Журнал::Запись(L"Файл = ", __FILEW__);

					Журнал::Запись(L"Номер строки = ", __LINE__);

					// Съедаем исключение

					return 1;
				}
			}




			case
			WM_DESTROY:
			{
				Фреймворк::PostQuitMessage(0);

				break;
			}




			default:
			{
				return
				DefWindowProc(hWnd, Message, wParam, lParam);
			}
		}




		return 0;
	}




	#if defined(_WIN64)
		#define Имя_Оконного_Класса_ (Коммуникация::Хук_Контроллеры::_64::Имя_Оконного_Класса)
	#else
		#define Имя_Оконного_Класса_ (Коммуникация::Хук_Контроллеры::_32::Имя_Оконного_Класса)
	#endif




	static
	proc
	Зарегистрировать_Оконный_Класс()
	{
		Фреймворк::WNDCLASSEXW WindowClassEx;

		Память::Обнулить(&WindowClassEx, length(Фреймворк::WNDCLASSEX));




		WindowClassEx.cbSize = length(Фреймворк::WNDCLASSEX);

		WindowClassEx.style = CS_HREDRAW | CS_VREDRAW;

		WindowClassEx.lpfnWndProc = Оконная_Процедура;

		WindowClassEx.hInstance = Хук_Контроллер::Описатель_Экземпляра;

		WindowClassEx.hbrBackground = (Фреймворк::HBRUSH)(COLOR_WINDOW + 1);

		WindowClassEx.lpszClassName = Имя_Оконного_Класса_;




		readonly
		Фреймворк::ATOM
		Window_Class_Atom =
		RegisterClassExW(&WindowClassEx);

		if (Window_Class_Atom == null)
		{
			Исключение_Системного_Окна Исключение_Системного_Окна;

			Исключение_Системного_Окна.Сообщение = L"Ошибка в RegisterClassExW()";

			Исключение_Системного_Окна.GetLastError = Фреймворк::GetLastError();

			Исключение_Системного_Окна.Параметры_Указатели[0] = &WindowClassEx;

			Исключение_Системного_Окна.Файл = __FILEW__;

			Исключение_Системного_Окна.Номер_Строки = __LINE__;

			throw Исключение_Системного_Окна;
		}
	}




	proc
	Создать()
	{
		if (Создано == true)
		{
			return;
		}




		Зарегистрировать_Оконный_Класс();




		Описатель =
		Фреймворк::CreateWindowExW
		(
			0,											// [in]           DWORD     dwExStyle
			Имя_Оконного_Класса_,						// [in, optional] LPCWSTR   lpClassName
			null,										// [in, optional] LPCWSTR   lpWindowName
			WS_OVERLAPPEDWINDOW,						// [in]           DWORD     dwStyle
			CW_USEDEFAULT,								// [in]           int       X
			0,											// [in]           int       Y
			CW_USEDEFAULT,								// [in]           int       nWidth
			0,											// [in]           int       nHeight
			nullptr,									// [in, optional] HWND      hWndParent
			nullptr,									// [in, optional] HMENU     hMenu
			Хук_Контроллер::Описатель_Экземпляра,		// [in, optional] HINSTANCE hInstance
			nullptr										// [in, optional] LPVOID    lpParam
		);




		if (Описатель == null)
		{
			Исключение_Системного_Окна Исключение_Системного_Окна;

			Исключение_Системного_Окна.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение_Системного_Окна.GetLastError = Фреймворк::GetLastError();

			Исключение_Системного_Окна.Параметры_Uni_16_Le[0] = Имя_Оконного_Класса_;

			Исключение_Системного_Окна.Параметры_Указатели[0] = Хук_Контроллер::Описатель_Экземпляра;

			Исключение_Системного_Окна.Файл = __FILEW__;

			Исключение_Системного_Окна.Номер_Строки = __LINE__;

			throw Исключение_Системного_Окна;
		}




		Создано =
		true;
	}




	proc
	Закрыть()
	{
		if (Создано == false)
		{
			return;
		}




		Фреймворк::BOOL
		Результат =
		Фреймворк::DestroyWindow(Описатель);




		if (!Результат)
		{
			readonly
			Фреймворк::DWORD
			Последняя_Ошибка =
			Фреймворк::GetLastError();




			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				// Окно уже может быть разрушено сообщением WM_CLOSE
			}
			else
			{
				Исключение_Системного_Окна Исключение_Системного_Окна;

				Исключение_Системного_Окна.Сообщение = L"Ошибка в DestroyWindow()";

				Исключение_Системного_Окна.GetLastError = Фреймворк::GetLastError();

				Исключение_Системного_Окна.Параметры_Указатели[0] = Описатель;

				Исключение_Системного_Окна.Файл = __FILEW__;

				Исключение_Системного_Окна.Номер_Строки = __LINE__;

				throw Исключение_Системного_Окна;
			}
		}




		Описатель = null;




		Результат =
		Фреймворк::UnregisterClassW
		(
			Имя_Оконного_Класса_,
			Хук_Контроллер::Описатель_Экземпляра
		);




		if (!Результат)
		{
			Исключение_Системного_Окна Исключение_Системного_Окна;

			Исключение_Системного_Окна.Сообщение = L"Ошибка в UnregisterClassW()";

			Исключение_Системного_Окна.GetLastError = Фреймворк::GetLastError();

			Исключение_Системного_Окна.Параметры_Uni_16_Le[0] = Имя_Оконного_Класса_;

			Исключение_Системного_Окна.Параметры_Указатели[0] = Хук_Контроллер::Описатель_Экземпляра;

			Исключение_Системного_Окна.Файл = __FILEW__;

			Исключение_Системного_Окна.Номер_Строки = __LINE__;

			throw Исключение_Системного_Окна;
		}




		Создано =
		false;
	}




	proc
	Отправить_Сообщение_WM_CLOSE()
	{
		readonly
		Фреймворк::HWND
		Локальный_Описатель =
		Описатель;




		if (Локальный_Описатель == null)
		{
			return;
		}




		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			Локальный_Описатель,		// [in] HWND   hWnd
			WM_CLOSE,					// [in] UINT   Msg
			0,							// [in] WPARAM wParam
			0							// [in] LPARAM lParam
		);




		// WM_CLOSE - If an application processes this message, it should return zero

		if (Результат != 0)
		{
			Исключение_Системного_Окна Исключение_Системного_Окна;

			Исключение_Системного_Окна.Сообщение = L"Ошибка в SendMessageW(WM_CLOSE)";

			Исключение_Системного_Окна.GetLastError = Фреймворк::GetLastError();

			Исключение_Системного_Окна.Параметры_Указатели[0] = Локальный_Описатель;

			Исключение_Системного_Окна.Файл = __FILEW__;

			Исключение_Системного_Окна.Номер_Строки = __LINE__;

			throw Исключение_Системного_Окна;
		}
	}
}
