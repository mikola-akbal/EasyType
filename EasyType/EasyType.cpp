#include "framework.h"
#include "EasyType.h"
#include "Notify.Window.h"
#include "Tray.Icon.h"
#include "Events.h"
#include "Hooks.h"
#include "Update.h"
#include "Periodic.Ask.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\window.functions.h"

#include "units\Единственный_Экземпляр.h"

HINSTANCE Instance_Handle = null;

HICON Application_Icon = null;

static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;
	windows_initialize();

	Application_Icon = LoadIconW((HINSTANCE)Instance_Handle, MAKEINTRESOURCE(IDI_EASYTYPE));
	if (!Application_Icon) {
		error_last();
		error("Initialize() - error in LoadIconW()");
	}

	return true;
}

static proc Release() {
	Periodic_Ask_Stop();
	Events_Release();
	Hooks_Stop();
	Tray_Icon_Release();
	Notify_Window_Release();
	Update_Release();

	//TODO: утерянный код
	//unique_instance_release();

	windows_release();
	executable_release();
	errors_release();
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
					 _In_opt_ HINSTANCE hPrevInstance,
					 _In_ LPWSTR lpCmdLine,
					 _In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	Instance_Handle = hInstance;

	do {
		if (!Initialize()) break;

		if (!Единственный_Экземпляр_Занять(L"0422CAF20EA74969BA8997DEA182E60E")) break;

		Update_Initialize();

		if (!Notify_Window_Create()) break;

		if (!Tray_Icon_Create()) break;

		if (!Hooks_Run()) break;

		if (!Events_Listen()) break;

		if (!Periodic_Ask_Run()) break;

		Update();

		MSG Message;
		while (GetMessageW(&Message, nullptr, 0, 0))
		{
			TranslateMessage(&Message);
			DispatchMessageW(&Message);
		}
	} while (0);

	Release();

	return 0;
}
