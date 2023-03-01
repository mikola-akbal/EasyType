#include "framework.h"

#include "units\errors.h"
#include "units\strings.h"

#include "..\Коммуникация\Коммуникация.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Диалог_О_Программе.h"
#include "Обновление_Индикации.h"
#include "Иконка_В_Трее.h"
#include "Активация_Раскладки_Клавиатуры.h"




static ATOM Window_Class_Atom = null;

static HMENU Описатель_Меню_В_Трее = null;

HWND Описатель_Окна_Коммуникации = null;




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
				HMENU SubMenu = GetSubMenu(Описатель_Меню_В_Трее, 0);

				if (!SubMenu)
				{
					error_last();

					error("Оконная_Процедура() - error in GetSubMenu()");

					break;
				}




				POINT Point;

				if (!GetCursorPos(&Point))
				{
					error_last();

					error("Оконная_Процедура() - error in GetCursorPos()");

					break;
				}




				/* Если не сделать окном переднего плана,
				 * менюшка не будет исчезать при клике вне её
				*/
				if (!SetForegroundWindow(Описатель_Окна_Коммуникации))
				{
					error_last();

					error("Оконная_Процедура() - error in SetForegroundWindow()");
				}




				TrackPopupMenu(SubMenu, TPM_RIGHTBUTTON, Point.x, Point.y, 0, Описатель_Окна_Коммуникации, NULL);
			}

			break;
		}




		case WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ:
		{
			DWORD Id_Потока = (DWORD)wParam;

			Активирована_Раскладка_Клавиатуры(Id_Потока);

			break;
		}




		//case WM_ИЗМЕНИЛСЯ_ЯЗЫК_ВВОДА:
		//{
		//	Обновить_Индикацию();

		//	break;
		//}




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
					Диалог_О_Программе_Показать();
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
	WNDCLASSEXW WindowClassEx;
	memset(&WindowClassEx, 0, sizeof(WNDCLASSEX));

	WindowClassEx.cbSize = sizeof(WNDCLASSEX);

	WindowClassEx.style = CS_HREDRAW | CS_VREDRAW;
	WindowClassEx.lpfnWndProc = Оконная_Процедура;
	WindowClassEx.hInstance = Описатель_Экземпляра;
	WindowClassEx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WindowClassEx.lpszClassName = Easy_Type_Имя_Оконного_Класса;

	Window_Class_Atom = RegisterClassExW(&WindowClassEx);

	if (!Window_Class_Atom) {
		error_last();

		error("Зарегистрировать_Оконный_Класс() - error in RegisterClassExW(&WindowClassEx)");

		return false;
	}

	return true;
}




static bool Меню_В_Трее_Подготовить() {
	Описатель_Меню_В_Трее = LoadMenuW(Описатель_Экземпляра, MAKEINTRESOURCE(IDR_TRAYMENU));

	if (!Описатель_Меню_В_Трее) {
		error_last();

		error("Меню_В_Трее_Подготовить() - error in LoadMenuW(IDR_TRAYMENU)");

		return false;
	}

	return true;
}




static proc Меню_В_Трее_Освободить() {
	if (Описатель_Меню_В_Трее) {
		DestroyMenu(Описатель_Меню_В_Трее);

		Описатель_Меню_В_Трее = null;
	}
}




bool Окно_Коммуникации_Создать() {
	if (!Зарегистрировать_Оконный_Класс()) return false;

	Описатель_Окна_Коммуникации = CreateWindowW(Easy_Type_Имя_Оконного_Класса, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, Описатель_Экземпляра, nullptr);

	if (!Описатель_Окна_Коммуникации) {
		error_last();

		error("Окно_Коммуникации_Создать() - error in CreateWindowW(Имя_Оконного_Класса, ...)");

		return false;
	}

	if (!Меню_В_Трее_Подготовить()) return false;

	return true;
}




proc Окно_Коммуникации_Закрыть() {
	Меню_В_Трее_Освободить();




	if (Описатель_Окна_Коммуникации) {
		DestroyWindow(Описатель_Окна_Коммуникации);

		Описатель_Окна_Коммуникации = null;
	}




	if (Window_Class_Atom) {
		if (!UnregisterClassW(Easy_Type_Имя_Оконного_Класса, Описатель_Экземпляра)) {
			error_last();

			error("Окно_Коммуникации_Закрыть() - error in UnregisterClassW(Имя_Оконного_Класса, Описатель_Экземпляра)");
		}

		Window_Class_Atom = null;
	}
}
