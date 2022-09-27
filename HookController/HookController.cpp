#include "framework.h"
#include "HookController.h"
#include "ControlWindow.h"
#include "HookLibrary.h"
#include "Hooks.h"

#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\executable\executable.h"
#include "..\..\M.low.level\units\strings\strings.h"

//TODO: утерянный код
//#include "..\..\M.low.level\units\unique.instance\unique.instance.h"

HINSTANCE InstanceHandle = null;

static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;

	return true;
}

static proc Release() {
	ControlWindowRelease();
	HooksRelease();
	HookLibraryRelease();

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

	InstanceHandle = hInstance;

	do {
		if (!Initialize()) break;

		//TODO: утерянный код
		//if (!unique_instance_acquire(UniqueInstanceGuid, true)) break;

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
