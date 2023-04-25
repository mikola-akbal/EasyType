namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "..\Коммуникация\Коммуникация.h"

#include "Units\Строка.h"
#include "Units\Журнал.h"




#include "Hook.Controller.h"
#include "Хуки.h"




namespace Окно_Коммуникации
{
	#if defined(_WIN64)
		#define Имя_Оконного_Класса Хук_Контроллер_64_Имя_Оконного_Класса
	#else
		#define Имя_Оконного_Класса Хук_Контроллер_32_Имя_Оконного_Класса
	#endif




	/// <summary>
	/// Флаг, показывающий, что окно коммуникации создано
	/// </summary>
	static
	bool
	Создано = false;




	static
	Framework::ATOM
	Window_Class_Atom = null;




	static
	Framework::HWND
	Описатель = null;




	static
	Framework::LRESULT
	CALLBACK
	Оконная_Процедура(Framework::HWND hWnd, Framework::UINT Message, Framework::WPARAM wParam, Framework::LPARAM lParam)
	{
		switch (Message)
		{
			case WM_Команда_Хук_Контроллеру_Установить_Хуки:
			{
				try
				{
					Хуки::Установить();

					return LRESULT_Успех_Команды_Хук_Контроллера;
				}
				catch (readonly Хуки::Исключение_Хука & Исключение_Хука)
				{
					Журнал::Запись_Исключение(&Исключение_Хука);

					return LRESULT_Неудача_Команды_Хук_Контроллера;
				}
			}




			case WM_Команда_Хук_Контроллеру_Убрать_Хуки:
			{
				try
				{
					Хуки::Убрать();

					return LRESULT_Успех_Команды_Хук_Контроллера;
				}
				catch (readonly Хуки::Исключение_Хука & Исключение_Хука)
				{
					Журнал::Запись_Исключение(&Исключение_Хука);

					return LRESULT_Неудача_Команды_Хук_Контроллера;
				}
			}




			case WM_DESTROY:
			{
				Framework::PostQuitMessage(0);

				break;
			}




			default:
			{
				return DefWindowProc(hWnd, Message, wParam, lParam);
			}
		}




		return 0;
	}




	static
	proc
	Зарегистрировать_Оконный_Класс()
	{
		Framework::WNDCLASSEXW WindowClassEx;

		Память::Обнулить(&WindowClassEx, length(Framework::WNDCLASSEX));




		WindowClassEx.cbSize = length(Framework::WNDCLASSEX);

		WindowClassEx.style = CS_HREDRAW | CS_VREDRAW;

		WindowClassEx.lpfnWndProc = Оконная_Процедура;

		WindowClassEx.hInstance = Хук_Контроллер::Описатель_Экземпляра;

		WindowClassEx.hbrBackground = (Framework::HBRUSH)(COLOR_WINDOW + 1);

		WindowClassEx.lpszClassName = Имя_Оконного_Класса;




		Window_Class_Atom = RegisterClassExW(&WindowClassEx);

		if (Window_Class_Atom == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в RegisterClassExW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = &WindowClassEx;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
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




		Описатель = Framework::CreateWindowExW
		(
			0,											// [in]           DWORD     dwExStyle
			Имя_Оконного_Класса,						// [in, optional] LPCWSTR   lpClassName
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
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = Хук_Контроллер::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создано = true;
	}




	proc
	Закрыть()
	{
		if (Создано == false)
		{
			return;
		}




		Framework::BOOL Результат = Framework::DestroyWindow(Описатель);

		if (!Результат)
		{
			Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				// Окно уже может быть разрушено сообщением WM_CLOSE
			}
			else
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в DestroyWindow()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		Результат = Framework::UnregisterClassW(Имя_Оконного_Класса, Хук_Контроллер::Описатель_Экземпляра);

		if (!Результат)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в UnregisterClassW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = Хук_Контроллер::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создано = false;
	}
}
