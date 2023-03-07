#include "framework.h"

#include "Клавиатура.h"




BOOL APIENTRY DllMain(HMODULE hModule,
					  DWORD ul_reason_for_call,
					  LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		{
			Клавиатура_Инициализировать();

			break;
		}




		case DLL_PROCESS_DETACH:
		{
			break;
		}
	}




	return TRUE;
}
