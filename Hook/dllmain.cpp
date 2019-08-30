#include "framework.h"

#include "KeyboardLayoutSwitcher.h"

BOOL APIENTRY DllMain( HMODULE hModule,
					   DWORD ul_reason_for_call,
					   LPVOID lpReserved)
{
	switch (ul_reason_for_call) {
		case DLL_PROCESS_ATTACH:
		{
			KeyboardLayoutSwitcherInitialize();
			break;
		}

		case DLL_PROCESS_DETACH:
		{
			KeyboardLayoutSwitcherRelease();
			break;
		}
	}

	return TRUE;
}
