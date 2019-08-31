#include "framework.h"
#include "HookController.h"
#include "UniqueInstance.h"
#include "ControlWindow.h"
#include "KeyboardHook.h"
#include "WindowProcedureHook.h"
#include "HookLibrary.h"

#include "..\units\crt\crt.h"
#include "..\units\errors\errors.h"
#include "..\units\executable\executable.h"
#include "..\units\strings\strings.h"

HINSTANCE InstanceHandle = null;

static bool Initialize() {
	crt_initialize();
	errors_initialize();
	if (!executable_initialize()) return false;

	return true;
}

static proc Release() {
	ControlWindowRelease();
	KeyboardHookRelease();
	WindowProcedureHookRelease();
	HookLibraryRelease();
	UniqueInstanceRelease();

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

		if (!HookLibraryLoad()) break;

		if (!ControlWindowCreate()) break;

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
