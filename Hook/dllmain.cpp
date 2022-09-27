#include "framework.h"

#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\executable\executable.h"

#include "Keyboard.h"
#include "Caret.h"

BOOL APIENTRY DllMain( HMODULE hModule,
					   DWORD ul_reason_for_call,
					   LPVOID lpReserved)
{
	switch (ul_reason_for_call) {
		case DLL_PROCESS_ATTACH:
		{
			errors_initialize();
			executable_initialize();

			KeyboardInitialize();

			break;
		}

		case DLL_PROCESS_DETACH:
		{
			CaretRelease();

			executable_release();
			errors_release();

			break;
		}
	}

	return TRUE;
}
