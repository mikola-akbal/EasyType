namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Исключение.h"
#include "Libraries\Журнал.h"




#include "Раскладки.h"




Фреймворк::BOOL
APIENTRY
DllMain
(
	Фреймворк::HMODULE hModule,
	Фреймворк::DWORD ul_reason_for_call,
	Фреймворк::LPVOID lpReserved
)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		{
			// В случае исключения при загрузке раскладок ничего не делаем.
			// Раскладки, которые успели загрузится в список раскладок, - корректны.




			try
			{
				Раскладки::Загрузить();
			}
			catch (readonly Исключение & Исключение)
			{
				Журнал::Запись_Исключение(&Исключение);

				// Съедаем исключение
			}
			catch (...)
			{
				Журнал::Запись(L"Исключение ...");

				Журнал::Запись(L"Файл = ", __FILEW__);

				Журнал::Запись(L"Номер строки = ", __LINE__);

				// Съедаем исключение
			}




			break;
		}




		case DLL_PROCESS_DETACH:
		{
			try
			{
				Раскладки::Освободить();
			}
			catch (readonly Исключение & Исключение)
			{
				Журнал::Запись_Исключение(&Исключение);

				// Съедаем исключение
			}
			catch (...)
			{
				Журнал::Запись(L"Исключение ...");

				Журнал::Запись(L"Файл = ", __FILEW__);

				Журнал::Запись(L"Номер строки = ", __LINE__);

				// Съедаем исключение
			}




			break;
		}
	}




	return TRUE;
}
