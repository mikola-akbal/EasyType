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
			// Согласно рекомендациям Microsoft по разработке DLL,
			// вызывать функции из библиотеки User32 внутри DllMain не следует,
			// так как это может привести к взаимным блокировкам (deadlocks) и проблемам при инициализации.
			// 
			// Поэтому загрузку раскладок выполняем в перехватчике клавиатурного ввода.

			break;
		}
	}




	return
	TRUE;
}
