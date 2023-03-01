#include "framework.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "About.Dialog.h"
#include "Update.h"

#include "..\Коммуникация\Коммуникация.h"

#include "units\errors.h"
#include "units\strings.h"




static ATOM WindowClassAtom = null;

static HMENU TrayMenuHandle = null;

HWND Описатель_Окна_Коммуникации = null;




static
LRESULT
CALLBACK
WindowProcedure(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
		case  WM_EASY_TYPE_CALLBACK_MESSAGE:
		{
			if (lParam == WM_RBUTTONUP) {
				HMENU SubMenu = GetSubMenu(TrayMenuHandle, 0);
				if (!SubMenu) {
					error_last();
					error("WindowProcedure() - error in GetSubMenu()");
					break;
				}

				POINT Point;
				if (!GetCursorPos(&Point)) {
					error_last();
					error("WindowProcedure() - error in GetCursorPos()");
					break;
				}

				/* Если не сделать окном переднего плана,
				 * менюшка не будет исчезать при клике вне её
				*/
				if (!SetForegroundWindow(Описатель_Окна_Коммуникации)) {
					error_last();
					error("WindowProcedure() - error in SetForegroundWindow()");
				}

				TrackPopupMenu(SubMenu, TPM_RIGHTBUTTON, Point.x, Point.y, 0, Описатель_Окна_Коммуникации, NULL);
			}

			break;
		}




		case WM_EASY_TYPE_INPUT_LANGUAGE_CHANGE:
		{
			Update();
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
					About_Dialog_Show();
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
	WindowClassEx.lpfnWndProc = WindowProcedure;
	WindowClassEx.hInstance = Instance_Handle;
	WindowClassEx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WindowClassEx.lpszClassName = Easy_Type_Имя_Оконного_Класса;

	WindowClassAtom = RegisterClassExW(&WindowClassEx);
	if (!WindowClassAtom) {
		error_last();
		error("Зарегистрировать_Оконный_Класс() - error in RegisterClassExW(&WindowClassEx)");
		return false;
	}

	return true;
}




static bool TrayMenuPrepare() {
	TrayMenuHandle = LoadMenuW(Instance_Handle, MAKEINTRESOURCE(IDR_TRAYMENU));
	if (!TrayMenuHandle) {
		error_last();
		error("TrayMenuPrepare() - error in LoadMenuW(IDR_TRAYMENU)");
		return false;
	}

	return true;
}




static proc TrayMenuRelease() {
	if (TrayMenuHandle) {
		DestroyMenu(TrayMenuHandle);
		TrayMenuHandle = null;
	}
}




bool Окно_Коммуникации_Создать() {
	if (!Зарегистрировать_Оконный_Класс()) return false;

	Описатель_Окна_Коммуникации = CreateWindowW(Easy_Type_Имя_Оконного_Класса, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, Instance_Handle, nullptr);

	if (!Описатель_Окна_Коммуникации) {
		error_last();
		error("Окно_Коммуникации_Создать() - error in CreateWindowW(Имя_Оконного_Класса, ...)");
		return false;
	}

	if (!TrayMenuPrepare()) return false;

	return true;
}




proc Окно_Коммуникации_Закрыть() {
	TrayMenuRelease();

	if (Описатель_Окна_Коммуникации) {
		DestroyWindow(Описатель_Окна_Коммуникации);
		Описатель_Окна_Коммуникации = null;
	}

	if (WindowClassAtom) {
		if (!UnregisterClassW(Easy_Type_Имя_Оконного_Класса, Instance_Handle)) {
			error_last();
			error("Окно_Коммуникации_Закрыть() - error in UnregisterClassW(Имя_Оконного_Класса, Instance_Handle)");
		}

		WindowClassAtom = null;
	}
}
