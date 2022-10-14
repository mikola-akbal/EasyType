#include "errors.h"
#include "executable.h"
#include "strings.h"
#include "Единственный_Экземпляр.h"
#include "Исключение.h"

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
}




static Windows::HANDLE Описатель_Файла = null;




bool Единственный_Экземпляр_Занять(const wchar_t * Guid_Приложения)
{
	if (!executable_initialize()) throw new Исключение(L"!executable_initialize()");

	errors_initialize();




	const uint Длина_Буфера = 1024;

	wchar_t Буфер[Длина_Буфера];

	Буфер[0] = 0x0000;

	if (!wchar_t_append(Буфер, Длина_Буфера, executable->path)) throw new Исключение(L"!wchar_t_append(Буфер, Длина_Буфера, executable->path)");

	if (!wchar_t_append(Буфер, Длина_Буфера, L".")) throw new Исключение(L"!wchar_t_append(Буфер, Длина_Буфера, L\".\")");

	if (!wchar_t_append(Буфер, Длина_Буфера, Guid_Приложения)) throw new Исключение(L"!wchar_t_append(Буфер, Длина_Буфера, Guid_Приложения)");

	const wchar_t * Имя_Файла = Буфер;




	Описатель_Файла = Windows::CreateFileW(
		Имя_Файла,                                         // LPCWSTR lpFileName,

		GENERIC_READ | GENERIC_WRITE,                      // DWORD dwDesiredAccess,

		// 0 - Prevents subsequent open operations
		// on a file or device if they request delete,
		// read, or write access.
		0,                                                 // DWORD dwShareMode,

		null,                                              // LPSECURITY_ATTRIBUTES lpSecurityAttributes,

		// Creates a new file,
		// only if it does not already exist.
		// If the specified file exists,
		// the function failsand the last -
		// error code is set to ERROR_FILE_EXISTS(80).
		CREATE_NEW,                                        // DWORD dwCreationDisposition,

		FILE_ATTRIBUTE_HIDDEN | FILE_FLAG_DELETE_ON_CLOSE, // DWORD dwFlagsAndAttributes,

		null                                               // HANDLE hTemplateFile
	);




	if(Описатель_Файла == (Windows::HANDLE)(Windows::LONG_PTR)(-1)) // INVALID_HANDLE_VALUE
	{
		Windows::DWORD Последняя_Ошибка = Windows::GetLastError();

		if(Последняя_Ошибка == ERROR_FILE_EXISTS)
		{
			return false;
		}




		error_last();

		return false;
	}




	return true;
}
