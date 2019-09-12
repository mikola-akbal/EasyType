#include "framework.h"
#include "EasyType.h"
#include "UniqueInstance.h"
#include "NotifyWindow.h"
#include "TrayIcon.h"
#include "Events.h"
#include "Hooks.h"
#include "Update.h"
#include "PeriodicAsk.h"

#include "..\..\units\errors\errors.h"
#include "..\..\units\crt\crt.h"
#include "..\..\units\executable\executable.h"
#include "..\..\units\window.functions\window.functions.h"
#include "..\..\units\registry\registry.h"

HINSTANCE InstanceHandle = null;

HICON ApplicationIcon = null;

static bool Initialize() {
	crt_initialize();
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
	UniqueInstanceRelease();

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

		if (!UniqueInstanceAcquireMutex()) break;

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
