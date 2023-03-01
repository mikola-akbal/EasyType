#include "framework.h"
#include "Hook.Controller.h"
#include "Control.Window.h"
#include "Hook.Library.h"
#include "Перехватчики.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\strings.h"

#include "units\unique.instance.h"

HINSTANCE Instance_Handle = null;

static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;

	return true;
}

static proc Release() {
	Control_Window_Release();
	Перехватчики_Убрать();
	Hook_Library_Release();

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

		if (!unique_instance_in_logon_session_acquire()) break;

		if (!Hook_Library_Load()) break;

		if (!Control_Window_Create()) break;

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
