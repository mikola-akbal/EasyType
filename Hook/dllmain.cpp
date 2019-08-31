#include "framework.h"

#include "..\units\crt\crt.h"
#include "..\units\errors\errors.h"
#include "..\units\executable\executable.h"

#include "KeyboardLayoutSwitcher.h"
#include "CaretColoring.h"

BOOL APIENTRY DllMain( HMODULE hModule,
					   DWORD ul_reason_for_call,
					   LPVOID lpReserved)
{
	switch (ul_reason_for_call) {
		case DLL_PROCESS_ATTACH:
		{
			crt_initialize();
			errors_initialize();
			executable_initialize();
			KeyboardLayoutSwitcherInitialize();
			break;
		}

		case DLL_PROCESS_DETACH:
		{
			CaretColoringRelease();
			executable_release();
			errors_release();
			break;
		}
	}

	return TRUE;
}
