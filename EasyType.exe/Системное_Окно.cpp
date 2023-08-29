namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Журнал.h"
#include "Units\Строка.h"




#include "..\Коммуникация\Коммуникация.h"

#include "EasyType.exe.h"
#include "Системное_Окно.h"
#include "Диалог_О_Программе.h"
#include "Иконка_В_Трее.h"
#include "Состояние_EasyType.h"




namespace Системное_Окно
{
	/// <summary>
	/// Флаг, показывающий, что системное окно создано
	/// </summary>
	static
	bool
	Создано = false;




	/// <summary>
	/// Описатель системного окна
	/// </summary>
	Framework::HWND
	Описатель = null;




	/// <summary>
	/// Меню в трее
	/// </summary>
	namespace Меню_В_Трее
	{
		/// <summary>
		/// Описатель меню в трее
		/// </summary>
		static
		Framework::HMENU
		Описатель = null;




		static
		proc
		Инициализировать()
		{
			Меню_В_Трее::Описатель =
			Framework::LoadMenuW
			(
				EasyType_Exe::Описатель_Экземпляра,
				(readonly uni_16_le *)IDR_TRAYMENU
			);

			if (Меню_В_Трее::Описатель == null)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в LoadMenuW()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

				Исключение.Параметры_Uint64[0] = IDR_TRAYMENU;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		static
		proc
		Освободить()
		{
			if (Меню_В_Трее::Описатель != null)
			{
				readonly
				Framework::BOOL
				Результат =
				DestroyMenu(Меню_В_Трее::Описатель);

				if (!Результат)
				{
					Исключение Исключение;

					Исключение.Сообщение = L"Ошибка в DestroyMenu()";

					Исключение.GetLastError = Framework::GetLastError();

					Исключение.Параметры_Указатели[0] = Меню_В_Трее::Описатель;

					Исключение.Файл = __FILEW__;

					Исключение.Номер_Строки = __LINE__;

					throw Исключение;
				}




				Меню_В_Трее::Описатель = null;
			}
		}




		static
		proc
		Отобразить()
		{
			readonly
			Framework::HMENU
			Подменю =
			GetSubMenu(Меню_В_Трее::Описатель, 0);

			if (Подменю == null)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetSubMenu()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Меню_В_Трее::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Framework::POINT
			Точка;




			Framework::BOOL
			Результат =
			Framework::GetCursorPos(&Точка);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetCursorPos()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = &Точка;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Если не сделать окном переднего плана,
			// менюшка не будет исчезать при клике вне её

			Результат =
			SetForegroundWindow(Системное_Окно::Описатель);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SetForegroundWindow()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Системное_Окно::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Результат =
			TrackPopupMenu
			(
				Подменю,
				TPM_RIGHTBUTTON,
				Точка.x,
				Точка.y,
				0,
				Системное_Окно::Описатель,
				NULL
			);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в TrackPopupMenu()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Подменю;

				Исключение.Параметры_Указатели[1] = Системное_Окно::Описатель;

				Исключение.Параметры_Uint64[0] = Точка.x;

				Исключение.Параметры_Uint64[1] = Точка.y;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}
	}




	static
	Framework::LRESULT
	CALLBACK
	Оконная_Процедура
	(
		Framework::HWND hWnd,
		Framework::UINT Message,
		Framework::WPARAM wParam,
		Framework::LPARAM lParam
	)
	{
		branch (Message)
		{
			equal WM_Сообщение_Из_Трея:
			{
				if (lParam == WM_RBUTTONUP)
				{
					Меню_В_Трее::Отобразить();
				}

				break;
			}




			equal WM_COMMAND:
			{
				readonly
				Framework::WORD
				Команда =
				(uint16)wParam;




				branch (Команда)
				{
					equal IDCLOSE:
					{
						Системное_Окно::Отправить_Сообщение_WM_CLOSE();

						break;
					}




					equal ID_MENU_ITEM_ABOUT:
					{
						Диалог_О_Программе::Показать();

						break;
					}




					other:
					{
						return DefWindowProc(hWnd, Message, wParam, lParam);
					}
				}




				break;
			}




			equal WM_DESTROY:
			{
				Framework::PostQuitMessage(0);

				break;
			}




			other:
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
		Framework::WNDCLASSEXW Window_Class_Ex;

		Память::Обнулить(&Window_Class_Ex, length(Framework::WNDCLASSEX));




		Window_Class_Ex.cbSize = length(Framework::WNDCLASSEX);

		Window_Class_Ex.style = CS_HREDRAW | CS_VREDRAW;

		Window_Class_Ex.lpfnWndProc = Оконная_Процедура;

		Window_Class_Ex.hInstance = EasyType_Exe::Описатель_Экземпляра;

		Window_Class_Ex.hbrBackground = (Framework::HBRUSH)(COLOR_WINDOW + 1);

		Window_Class_Ex.lpszClassName = Коммуникация::EasyType_Exe::Имя_Оконного_Класса;




		readonly
		Framework::ATOM
		Window_Class_Atom =
		Framework::RegisterClassExW(&Window_Class_Ex);

		if (Window_Class_Atom == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в RegisterClassExW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = &Window_Class_Ex;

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




		Системное_Окно::Описатель =
		CreateWindowExW
		(
			0,													// [in]           DWORD     dwExStyle
			Коммуникация::EasyType_Exe::Имя_Оконного_Класса,		// [in, optional] LPCWSTR   lpClassName
			null,												// [in, optional] LPCWSTR   lpWindowName
			WS_OVERLAPPEDWINDOW,								// [in]           DWORD     dwStyle
			CW_USEDEFAULT,										// [in]           int       X
			0,													// [in]           int       Y
			CW_USEDEFAULT,										// [in]           int       nWidth
			0,													// [in]           int       nHeight
			nullptr,											// [in, optional] HWND      hWndParent
			nullptr,											// [in, optional] HMENU     hMenu
			EasyType_Exe::Описатель_Экземпляра,						// [in, optional] HINSTANCE hInstance
			nullptr												// [in, optional] LPVOID    lpParam
		);

		if (Системное_Окно::Описатель == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Коммуникация::EasyType_Exe::Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Меню_В_Трее::Инициализировать();




		Создано = true;
	}




	proc
	Закрыть()
	{
		if (Создано == false)
		{
			return;
		}




		Меню_В_Трее::Освободить();




		Framework::BOOL
		Результат =
		Framework::DestroyWindow(Системное_Окно::Описатель);

		if (!Результат)
		{
			readonly
			Framework::DWORD
			Последняя_Ошибка =
			Framework::GetLastError();

			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				// Окно уже закрыто сообщением WM_CLOSE, которое посылает меню в трее
			}
			else
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в DestroyWindow()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Системное_Окно::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		Системное_Окно::Описатель = null;




		Результат =
		Framework::UnregisterClassW
		(
			Коммуникация::EasyType_Exe::Имя_Оконного_Класса,
			EasyType_Exe::Описатель_Экземпляра
		);

		if (!Результат)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в UnregisterClassW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Коммуникация::EasyType_Exe::Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создано = false;
	}




	proc
	Отправить_Сообщение_WM_CLOSE()
	{
		readonly
		Framework::HWND
		Локальный_Описатель = Системное_Окно::Описатель;




		if (Локальный_Описатель == null)
		{
			return;
		}




		readonly
		Framework::LRESULT
		Результат =
		Framework::SendMessageW
		(
			Локальный_Описатель,		// [in] HWND   hWnd
			WM_CLOSE,					// [in] UINT   Msg
			0,							// [in] WPARAM wParam
			0							// [in] LPARAM lParam
		);




		// WM_CLOSE - If an application processes this message, it should return zero

		if (Результат != 0)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(WM_CLOSE)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Локальный_Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
