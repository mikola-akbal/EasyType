#include "framework.h"

#include "units\errors.h"
#include "units\executable.h"

#include "Клавиатура.h"




BOOL APIENTRY DllMain(HMODULE hModule,
					  DWORD ul_reason_for_call,
					  LPVOID lpReserved)
{
	switch (ul_reason_for_call) {
		case DLL_PROCESS_ATTACH:
		{
			errors_initialize();
			executable_initialize();

			Клавиатура_Инициализировать();

			break;
		}




		case DLL_PROCESS_DETACH:
		{
			executable_release();
			errors_release();

			break;
		}
	}




	return TRUE;
}
