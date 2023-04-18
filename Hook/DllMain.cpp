namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Units\Исключение.h"
#include ".\Units\errors.h"




#include ".\Раскладки.h"




Framework::BOOL
APIENTRY
DllMain
(
	Framework::HMODULE hModule,
	Framework::DWORD ul_reason_for_call,
	Framework::LPVOID lpReserved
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
				error(L"Исключение.Имя_Типа = ", Исключение.Имя_Типа);
				if (Исключение.Сообщение != null) { error(L"Исключение.Сообщение = ", Исключение.Сообщение); }
				error(L"Исключение.Файл = ", Исключение.Файл);
				error_uint64(L"Исключение.Номер_Строки = ", Исключение.Номер_Строки);

				// Съедаем исключение
			}
			catch (...)
			{
				error(L"Исключение ...");
				error(L"Файл = ", __FILEW__);
				error_uint64(L"Номер строки = ", __LINE__);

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
				error(L"Исключение.Имя_Типа = ", Исключение.Имя_Типа);
				if (Исключение.Сообщение != null) { error(L"Исключение.Сообщение = ", Исключение.Сообщение); }
				error(L"Исключение.Файл = ", Исключение.Файл);
				error_uint64(L"Исключение.Номер_Строки = ", Исключение.Номер_Строки);

				// Съедаем исключение
			}
			catch (...)
			{
				error(L"Исключение ...");
				error(L"Файл = ", __FILEW__);
				error_uint64(L"Номер строки = ", __LINE__);

				// Съедаем исключение
			}




			break;
		}
	}




	return TRUE;
}
