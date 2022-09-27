#include "framework.h"
#include "EasyType.h"
#include "NotifyWindow.h"
#include "TrayIcon.h"
#include "Events.h"
#include "Hooks.h"
#include "Update.h"
#include "PeriodicAsk.h"

#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\executable\executable.h"
#include "..\..\M.low.level\units\window.functions\window.functions.h"

//TODO: утерянный код
//#include "..\..\M.low.level\units\unique.instance\unique.instance.h"

HINSTANCE InstanceHandle = null;

HICON ApplicationIcon = null;

static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;
	windows_initialize();

	ApplicationIcon = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCE(IDI_EASYTYPE));
	if (!ApplicationIcon) {
		error_last();
		error("Initialize() - error in LoadIconW()");
	}

	return true;
}

static proc Release() {
	PeriodicAskStop();
	EventsRelease();
	HooksStop();
	TrayIconRelease();
	NotifyWindowRelease();
	UpdateRelease();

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

	InstanceHandle = hInstance;

	do {
		if (!Initialize()) break;

		//TODO: утерянный код
		//if (!unique_instance_in_logon_session_acquire(L"0422CAF20EA74969BA8997DEA182E60E")) break;

		UpdateInitialize();

		if (!NotifyWindowCreate()) break;

		if (!TrayIconCreate()) break;

		if (!HooksRun()) break;

		if (!EventsListen()) break;

		if (!PeriodicAskRun()) break;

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
