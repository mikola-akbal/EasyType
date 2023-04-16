#include "framework.h"

#include "Раскладки.h"




BOOL
APIENTRY
DllMain
(
	HMODULE hModule,
	DWORD ul_reason_for_call,
	LPVOID lpReserved
)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		{
			Раскладки::Загрузить();

			break;
		}




		case DLL_PROCESS_DETACH:
		{
			Раскладки::Освободить();

			break;
		}
	}




	return TRUE;
}
