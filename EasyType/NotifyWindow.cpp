#include "framework.h"

#include "EasyType.h"
#include "NotifyWindow.h"
#include "AboutDialog.h"
#include "SettingsDialog.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"

static const wchar_t * WindowClassName = L"WindowClass05EE918B6A184773A35DE16459D94FDC";

static ATOM WindowClassAtom = null;
static HMENU TrayMenuHandle = null;

HWND NotifyWindowHandle = null;

static LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
		case WM_NOTIFY_WINDOW_CALLBACK_MESSAGE:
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
				if (!SetForegroundWindow(NotifyWindowHandle)) {
					error_last();
					error("WindowProcedure() - error in SetForegroundWindow()");
				}

				TrackPopupMenu(SubMenu, TPM_RIGHTBUTTON, Point.x, Point.y, 0, NotifyWindowHandle, NULL);
			}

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
					AboutDialogShow();
					break;
				}

				case ID_MENU_ITEM_SETTINGS:
				{
					SettingsDialogShow();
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

static bool RegisterWindowClass()
{
	WNDCLASSEXW WindowClassEx;
	memset(&WindowClassEx, 0, sizeof(WNDCLASSEX));

	WindowClassEx.cbSize = sizeof(WNDCLASSEX);

	WindowClassEx.style = CS_HREDRAW | CS_VREDRAW;
	WindowClassEx.lpfnWndProc = WindowProcedure;
	WindowClassEx.hInstance = InstanceHandle;
	WindowClassEx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WindowClassEx.lpszClassName = WindowClassName;

	WindowClassAtom = RegisterClassExW(&WindowClassEx);
	if (!WindowClassAtom) {
		error_last();
		error("RegisterWindowClass() - error in RegisterClassExW(&WindowClassEx)");
		return false;
	}

	return true;
}

static bool TrayMenuPrepare() {
	TrayMenuHandle = LoadMenuW(InstanceHandle, MAKEINTRESOURCE(IDR_TRAYMENU));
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

bool NotifyWindowCreate() {
	if (!RegisterWindowClass()) return false;

	NotifyWindowHandle = CreateWindowW(WindowClassName, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, InstanceHandle, nullptr);

	if (!NotifyWindowHandle) {
		error_last();
		error("NotifyWindowCreate() - error in CreateWindowW(WindowClassName, ...)");
		return false;
	}

	if (!TrayMenuPrepare()) return false;

	return true;
}

proc NotifyWindowRelease() {
	TrayMenuRelease();

	if (NotifyWindowHandle) {
		DestroyWindow(NotifyWindowHandle);
		NotifyWindowHandle = null;
	}

	if (WindowClassAtom) {
		if (!UnregisterClassW(WindowClassName, InstanceHandle)) {
			error_last();
			error("NotifyWindowRelease() - error in UnregisterClassW(WindowClassName, InstanceHandle)");
		}

		WindowClassAtom = null;
	}
}
