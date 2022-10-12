#include "framework.h"
#include "Hook.Controller.h"
#include "Control.Window.h"
#include "Hook.Library.h"
#include "Hooks.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\strings.h"

//TODO: утерянный код
//#include "..\..\M.low.level\units\unique.instance\unique.instance.h"

HINSTANCE Instance_Handle = null;

static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;

	return true;
}

static proc Release() {
	Control_Window_Release();
	Hooks_Release();
	Hook_Library_Release();

	//TODO: утерянный код
	//unique_instance_release();

	executable_release();
	errors_release();
}

#if defined(_WIN64)
	#define UniqueInstanceGuid (L"049C5476AB7C4551A9DBBA83009581CD")
#else
	#define UniqueInstanceGuid (L"8519493A6F3844109CE35BFF0C7DE92E")
#endif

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

		//TODO: утерянный код
		//if (!unique_instance_acquire(UniqueInstanceGuid, true)) break;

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
