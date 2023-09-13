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




#include "Журнал.h"




/// <summary>
/// Максимальная длина файла журнала в байтах
/// </summary>
readonly
uint64
Журнал::Максимальная_Длина_Файла =
1024 * 1024;
