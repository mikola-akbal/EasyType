#include "framework.h"

#include "HookController.h"
#include "KeyboardHook.h"
#include "WindowProcedureHook.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"
#include "..\common\common.h"

#if defined(_WIN64)
	#define WindowClassName HookController64WindowClassName
#else
	#define WindowClassName HookController32WindowClassName
#endif

static ATOM WindowClassAtom = null;
static HWND ControlWindowHandle = null;

static LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
		case WM_HOOK_CONTROLLER_HOOK:
		{
			KeyboardHookSet();
			WindowProcedureHookSet();
			break;
		}

		case WM_HOOK_CONTROLLER_UNHOOK:
		{
			KeyboardHookRelease();
			WindowProcedureHookRelease();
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

bool ControlWindowCreate() {
	if (!RegisterWindowClass()) return false;

	ControlWindowHandle = CreateWindowW(WindowClassName, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, InstanceHandle, nullptr);

	if (!ControlWindowHandle) {
		error_last();
		error("ControlWindowCreate() - error in CreateWindowW(WindowClassName, ...)");
		return false;
	}

	return true;
}

proc ControlWindowRelease() {
	if (ControlWindowHandle) {
		DestroyWindow(ControlWindowHandle);
		ControlWindowHandle = null;
	}

	if (WindowClassAtom) {
		if (!UnregisterClassW(WindowClassName, InstanceHandle)) {
			error_last();
			error("ControlWindowRelease() - error in UnregisterClassW(WindowClassName, InstanceHandle)");
		}

		WindowClassAtom = null;
	}
}
