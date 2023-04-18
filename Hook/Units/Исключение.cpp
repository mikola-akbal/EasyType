namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Errno_H

		#define Errno_H

		#include <errno.h>

	#endif




	#ifndef Stdlib_H

		#define Stdlib_H

		#include <stdlib.h>

	#endif
}




#include ".\Generic.h"
#include ".\Исключение.h"




Исключение::Исключение()
{
	Имя_Типа = L"Исключение";

	GetLastError = Framework::GetLastError();

	Errno = *Framework::_errno();
}
