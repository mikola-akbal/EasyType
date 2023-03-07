#include "framework.h"

#include "units\errors.h"
#include "units\strings.h"

#include "..\Коммуникация\Коммуникация.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Диалог_О_Программе.h"
#include "Иконка_В_Трее.h"
#include "Раскладка_Потока.h"




namespace Окно_Коммуникации
{
	static ATOM Window_Class_Atom = null;

	HWND Описатель = null;




	/// <summary>
	/// Меню в трее
	/// </summary>
	namespace Меню_В_Трее
	{
		/// <summary>
		/// Описатель меню в трее
		/// </summary>
		static HMENU Описатель = null;




		static bool Подготовить()
		{
			Меню_В_Трее::Описатель = LoadMenuW(EasyType::Описатель_Экземпляра, MAKEINTRESOURCE(IDR_TRAYMENU));

			if (!Меню_В_Трее::Описатель)
			{
				error_last();

				error(L"Окно_Коммуникации::Меню_В_Трее::Подготовить() - error in LoadMenuW(IDR_TRAYMENU)");

				return false;
			}




			return true;
		}




		static proc Освободить()
		{
			if (Меню_В_Трее::Описатель)
			{
				DestroyMenu(Меню_В_Трее::Описатель);

				Меню_В_Трее::Описатель = null;
			}
		}
	}




	static
	LRESULT
	CALLBACK
	Оконная_Процедура(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
	{
		switch (Message)
		{
			case WM_СООБЩЕНИЕ_ИЗ_ТРЕЯ:
			{
				if (lParam == WM_RBUTTONUP)
				{
					HMENU SubMenu = GetSubMenu(Меню_В_Трее::Описатель, 0);

					if (!SubMenu)
					{
						error_last();

						error(L"Окно_Коммуникации::Оконная_Процедура() - error in GetSubMenu()");

						break;
					}




					POINT Point;

					if (!GetCursorPos(&Point))
					{
						error_last();

						error(L"Окно_Коммуникации::Оконная_Процедура() - error in GetCursorPos()");

						break;
					}




					/* Если не сделать окном переднего плана,
					 * менюшка не будет исчезать при клике вне её
					*/
					if (!SetForegroundWindow(Описатель))
					{
						error_last();

						error(L"Окно_Коммуникации::Оконная_Процедура() - error in SetForegroundWindow()");
					}




					TrackPopupMenu(SubMenu, TPM_RIGHTBUTTON, Point.x, Point.y, 0, Описатель, NULL);
				}

				break;
			}




			case WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ:
			{
				DWORD Id_Потока = (DWORD)wParam;

				Раскладка_Потока::Обновить_Состояние_EasyType(Id_Потока);

				break;
			}




			case WM_ИЗМЕНИЛСЯ_ЯЗЫК_ВВОДА:
			{
				DWORD Id_Потока = (DWORD)wParam;

				Раскладка_Потока::Обновить_Состояние_EasyType(Id_Потока);

				break;
			}




			case WM_COMMAND:
			{
				WORD Command = LOWORD(wParam);
				switch (Command)
				{
					case IDCLOSE:
					{
						SendMessageW(hWnd, WM_CLOSE, 0, 0);

						break;
					}




					case ID_MENU_ITEM_ABOUT:
					{
						Диалог_О_Программе::Показать();

						break;
					}




					default:
					{
						return DefWindowProc(hWnd, Message, wParam, lParam);
					}
				}




				break;
			}




			case WM_DESTROY:
			{
				PostQuitMessage(0);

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
	bool
	Зарегистрировать_Оконный_Класс()
	{
		WNDCLASSEXW Window_Class_Ex;
		memset(&Window_Class_Ex, 0, sizeof(WNDCLASSEX));

		Window_Class_Ex.cbSize = sizeof(WNDCLASSEX);

		Window_Class_Ex.style = CS_HREDRAW | CS_VREDRAW;
		Window_Class_Ex.lpfnWndProc = Оконная_Процедура;
		Window_Class_Ex.hInstance = EasyType::Описатель_Экземпляра;
		Window_Class_Ex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
		Window_Class_Ex.lpszClassName = EasyType_Имя_Оконного_Класса;

		Window_Class_Atom = RegisterClassExW(&Window_Class_Ex);

		if (!Window_Class_Atom)
		{
			error_last();

			error(L"Окно_Коммуникации::Зарегистрировать_Оконный_Класс() - error in RegisterClassExW(&Window_Class_Ex)");

			return false;
		}

		return true;
	}




	bool Создать()
	{
		if (!Зарегистрировать_Оконный_Класс())
		{
			return false;
		}




		Окно_Коммуникации::Описатель = CreateWindowW(EasyType_Имя_Оконного_Класса, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, EasyType::Описатель_Экземпляра, nullptr);

		if (!Окно_Коммуникации::Описатель)
		{
			error_last();

			error(L"Окно_Коммуникации::Создать() - error in CreateWindowW(Имя_Оконного_Класса, ...)");

			return false;
		}




		if (!Меню_В_Трее::Подготовить())
		{
			return false;
		}




		return true;
	}




	proc Закрыть()
	{
		Меню_В_Трее::Освободить();




		if (Окно_Коммуникации::Описатель)
		{
			DestroyWindow(Окно_Коммуникации::Описатель);

			Окно_Коммуникации::Описатель = null;
		}




		if (Window_Class_Atom)
		{
			if (!UnregisterClassW(EasyType_Имя_Оконного_Класса, EasyType::Описатель_Экземпляра))
			{
				error_last();

				error(L"Окно_Коммуникации::Закрыть() - error in UnregisterClassW(Имя_Оконного_Класса, Описатель_Экземпляра)");
			}

			Window_Class_Atom = null;
		}
	}
}
