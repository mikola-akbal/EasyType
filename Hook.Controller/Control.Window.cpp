#include "framework.h"

#include "Hook.Controller.h"
#include "Перехватчики.h"

#include "units\errors.h"
#include "units\strings.h"

#include "..\Communication\Communication.h"

#if defined(_WIN64)
	#define Window_Class_Name Hook_Controller_64_Window_Class_Name
#else
	#define Window_Class_Name Hook_Controller_32_Window_Class_Name
#endif

static ATOM WindowClassAtom = null;
static HWND ControlWindowHandle = null;




static LRESULT CALLBACK Window_Procedure(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
		case WM_HOOK_CONTROLLER_HOOK:
		{
			Перехватчики_Установить();
			break;
		}

		case WM_HOOK_CONTROLLER_UNHOOK:
		{
			Перехватчики_Убрать();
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
	WindowClassEx.lpfnWndProc = Window_Procedure;
	WindowClassEx.hInstance = Instance_Handle;
	WindowClassEx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WindowClassEx.lpszClassName = Window_Class_Name;

	WindowClassAtom = RegisterClassExW(&WindowClassEx);
	if (!WindowClassAtom) {
		error_last();
		error("RegisterWindowClass() - error in RegisterClassExW(&WindowClassEx)");
		return false;
	}

	return true;
}




bool Control_Window_Create() {
	if (!RegisterWindowClass()) return false;

	ControlWindowHandle = CreateWindowW(Window_Class_Name, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, Instance_Handle, nullptr);

	if (!ControlWindowHandle) {
		error_last();
		error("Control_Window_Create() - error in CreateWindowW(Window_Class_Name, ...)");
		return false;
	}

	return true;
}




proc Control_Window_Release() {
	if (ControlWindowHandle) {
		DestroyWindow(ControlWindowHandle);
		ControlWindowHandle = null;
	}

	if (WindowClassAtom) {
		if (!UnregisterClassW(Window_Class_Name, Instance_Handle)) {
			error_last();
			error("Control_Window_Release() - error in UnregisterClassW(Window_Class_Name, Instance_Handle)");
		}

		WindowClassAtom = null;
	}
}
