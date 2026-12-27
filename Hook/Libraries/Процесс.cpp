namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Shellapi_H

		#define Shellapi_H

		#include <shellapi.h>

	#endif




	#ifndef Combaseapi_H

		#define Combaseapi_H

		#include <combaseapi.h>

	#endif
}




#include "Generic.h"
#include "Память.h"
#include "Строка.h"
#include "Процесс.h"




namespace
Процесс
{
	/// <summary>
	/// Инициализирует COM
	/// </summary>
	/// 
	/// <remarks>
	/// Возвращает bool - была ли инициализирована COM.
	/// COM держит какой-то счётчик инициализаций, поэтому для успешных инициализаций нужно вызывать деинициализацию.
	/// </remarks>
	static
	bool
	Инициализировать_COM()
	{
		// https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shellexecuteexw:
		// 
		// In that case, COM should be initialized as shown here:
		// 
		// CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE)

		readonly
		Фреймворк::HRESULT
		Результат =
		Фреймворк::CoInitializeEx
		(
			null,																			// [in, optional] LPVOID pvReserved
			Фреймворк::COINIT_APARTMENTTHREADED | Фреймворк::COINIT_DISABLE_OLE1DDE			// [in]           DWORD  dwCoInit
		);




		// То же, что и S_OK
		// 
		// winerror.h:
		// 
		// #define S_OK ((HRESULT)0L)
		#define S_OK_ (0)




		// The COM library was initialized successfully on this thread
		if (Результат == S_OK_)
		{
			return
			true;
		}




		// То же, что и S_FALSE
		// 
		// winerror.h:
		// 
		// #define S_FALSE ((HRESULT)1L)
		#define S_FALSE_ (1)




		// The COM library is already initialized on this thread
		if (Результат == S_FALSE_)
		{
			return
			true;
		}




		// То же, что и RPC_E_CHANGED_MODE
		// 
		// winerror.h:
		// 
		// #define RPC_E_CHANGED_MODE _HRESULT_TYPEDEF_(0x80010106L)
		#define RPC_E_CHANGED_MODE_ (0x80010106L)




		// RPC_E_CHANGED_MODE означает, что COM уже инициализирован в текущем потоке, но в другом режиме.
		// Это ошибка конкретного вызова CoInitializeEx(), но COM продолжает функционировать в ранее установленном режиме.
		// 
		// A previous call to CoInitializeEx specified an incompatible concurrency model for this thread.
		// This could also indicate that a change from neutral-threaded apartment to single-threaded apartment has occurred.
		// 
		// После RPC_E_CHANGED_MODE нельзя вызывать CoUninitialize()
		if (Результат == RPC_E_CHANGED_MODE_)
		{
			return
			false;
		}




		Процесс::Исключение Исключение;

		Исключение.Сообщение = L"Ошибка в CoInitializeEx()";

		Исключение.Код_Ошибки = Результат;

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	proc
	Создать
	(
		readonly uni_16_le * readonly Путь,
		readonly uni_16_le * readonly Аргументы
	)
	{
		if (Путь == null)
		{
			Процесс::Исключение Исключение;

			Исключение.Сообщение = L"Путь == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		// Аргументы могут быть равны null, поэтому проверка на null не нужна




		bool
		COM_Инициализирована =
		false;




		#undef Деинициализировать_COM

		#define Деинициализировать_COM()				\
				if (COM_Инициализирована == true)		\
				{										\
					Фреймворк::CoUninitialize();		\
														\
					COM_Инициализирована = false;		\
				}										\




		try
		{
			COM_Инициализирована =
			Инициализировать_COM();




			Фреймворк::SHELLEXECUTEINFOW
			SHELLEXECUTEINFOW;

			Память::Обнулить(&SHELLEXECUTEINFOW, length(SHELLEXECUTEINFOW));

			SHELLEXECUTEINFOW.cbSize = length(SHELLEXECUTEINFOW);

			SHELLEXECUTEINFOW.lpVerb = L"open";

			SHELLEXECUTEINFOW.lpFile = Путь;

			SHELLEXECUTEINFOW.lpParameters = Аргументы;

			SHELLEXECUTEINFOW.nShow = SW_SHOWNORMAL;




			Фреймворк::BOOL
			Результат =
			Фреймворк::ShellExecuteExW
			(
				&SHELLEXECUTEINFOW		// [in, out] SHELLEXECUTEINFOW * pExecInfo
			);




			if (!Результат)
			{
				Процесс::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в ShellExecuteExW()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uni_16_Le[0] = Путь;

				Исключение.Параметры_Uni_16_Le[1] = Аргументы;

				Исключение.Параметры_Указатели[0] = &SHELLEXECUTEINFOW;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Деинициализировать_COM();
		}
		catch (...)
		{
			Деинициализировать_COM();

			throw;
		}
	}




	uint32
	Id_Текущего()
	{
		return
		Фреймворк::GetCurrentProcessId();
	}




	uni_16_le *
	Путь(readonly uint32 Id_Процесса)
	{
		Фреймворк::HANDLE
		Описатель_Процесса =
		null;




		#undef Закрыть_Описатель_Процесса

		#define Закрыть_Описатель_Процесса()												\
			if (Описатель_Процесса != null)													\
			{																				\
				readonly																	\
				Фреймворк::BOOL																\
				Результат =																	\
				Фреймворк::CloseHandle(Описатель_Процесса);									\
																							\
				if (!Результат)																\
				{																			\
					Процесс::Исключение Исключение;											\
																							\
					Исключение.Сообщение = L"Ошибка в CloseHandle(Описатель_Процесса)";		\
																							\
					Исключение.GetLastError = Фреймворк::GetLastError();					\
																							\
					Исключение.Параметры_Указатели[0] = Описатель_Процесса;					\
																							\
					Исключение.Файл = __FILEW__;											\
																							\
					Исключение.Номер_Строки = __LINE__;										\
																							\
					throw Исключение;														\
				}																			\
																							\
																							\
																							\
																							\
				Описатель_Процесса = null;													\
			}																				\




		uni_16_le *
		Буфер_MAX_PATH =
		null;




		#undef Освободить_Буфер_MAX_PATH

		#define Освободить_Буфер_MAX_PATH()				\
			if (Буфер_MAX_PATH != null)					\
			{											\
				Память::Освободить(Буфер_MAX_PATH);		\
														\
				Буфер_MAX_PATH = null;					\
			}											\




		uni_16_le *
		Буфер_32768 =
		null;




		#undef Освободить_Буфер_32768

		#define Освободить_Буфер_32768()				\
			if (Буфер_32768 != null)					\
			{											\
				Память::Освободить(Буфер_32768);		\
														\
				Буфер_32768 = null;						\
			}											\




		try
		{
			Описатель_Процесса =
			Фреймворк::OpenProcess
			(
				PROCESS_QUERY_LIMITED_INFORMATION,		// [in] DWORD dwDesiredAccess
				FALSE,									// [in] BOOL  bInheritHandle
				Id_Процесса								// [in] DWORD dwProcessId
			);

			if (Описатель_Процесса == null)
			{
				Процесс::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в OpenProcess()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Сначала пробуем с буфером MAX_PATH

			readonly
			uint
			Длина_Буфера_MAX_PATH_В_Символах =
			MAX_PATH;

			Буфер_MAX_PATH =
			(uni_16_le *)
			Память::Выделить(Длина_Буфера_MAX_PATH_В_Символах * length(uni_16_le));




			uint32
			Длина_Буфера_MAX_PATH_В_Символах_И_Количество_Символов_Записанных_В_Буфер =
			(uint32)
			Длина_Буфера_MAX_PATH_В_Символах;




			readonly
			Фреймворк::BOOL
			Результат_MAX_PATH =
			Фреймворк::QueryFullProcessImageNameW
			(
				Описатель_Процесса,																					// [in]      HANDLE hProcess
				0,																									// [in]      DWORD  dwFlags
				Буфер_MAX_PATH,																						// [out]     LPWSTR lpExeName
				(Фреймворк::PDWORD)&Длина_Буфера_MAX_PATH_В_Символах_И_Количество_Символов_Записанных_В_Буфер		// [in, out] PDWORD lpdwSize
			);

			if (!Результат_MAX_PATH)
			{
				readonly
				uint32
				Последняя_Ошибка =
				Фреймворк::GetLastError();




				if (Последняя_Ошибка != ERROR_INSUFFICIENT_BUFFER)
				{
					Процесс::Исключение Исключение;

					Исключение.Сообщение = L"Ошибка в QueryFullProcessImageNameW()";

					Исключение.GetLastError = Последняя_Ошибка;

					Исключение.Параметры_Указатели[0] = Буфер_MAX_PATH;

					Исключение.Параметры_Uint[0] = Длина_Буфера_MAX_PATH_В_Символах;

					Исключение.Файл = __FILEW__;

					Исключение.Номер_Строки = __LINE__;

					throw Исключение;
				}
			}




			// Если размер буфера оказался достаточным
			if (Результат_MAX_PATH)
			{
				// Для гарантии завершаем строку null
				Буфер_MAX_PATH[Длина_Буфера_MAX_PATH_В_Символах - 1] = 0;




				// [in, out] lpdwSize - On success, receives the number of characters written to the buffer,
				// not including the null-terminating character
				// 
				// Если путь поместился в Буфер_MAX_PATH - возвращаем этот буфер
				// Для гарантии делаем эту дополнительную проверку

				if (Длина_Буфера_MAX_PATH_В_Символах_И_Количество_Символов_Записанных_В_Буфер <= Длина_Буфера_MAX_PATH_В_Символах - 1)
				{
					Закрыть_Описатель_Процесса();




					return
					Буфер_MAX_PATH;
				}
			}




			// Путь не (!) поместился в Буфер_MAX_PATH




			Освободить_Буфер_MAX_PATH();




			// Теперь пробуем с буфером 32768

			readonly
			uint
			Длина_Буфера_32768_В_Символах =
			32768;

			Буфер_32768 =
			(uni_16_le *)
			Память::Выделить(Длина_Буфера_32768_В_Символах * length(uni_16_le));




			uint32
			Длина_Буфера_32768_В_Символах_И_Количество_Символов_Записанных_В_Буфер =
			(uint32)
			Длина_Буфера_32768_В_Символах;




			readonly
			Фреймворк::BOOL
			Результат_32768 =
			Фреймворк::QueryFullProcessImageNameW
			(
				Описатель_Процесса,																				// [in]      HANDLE hProcess
				0,																								// [in]      DWORD  dwFlags
				Буфер_32768,																					// [out]     LPWSTR lpExeName
				(Фреймворк::PDWORD)&Длина_Буфера_32768_В_Символах_И_Количество_Символов_Записанных_В_Буфер		// [in, out] PDWORD lpdwSize
			);

			if (!Результат_32768)
			{
				Процесс::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в QueryFullProcessImageNameW()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Буфер_32768;

				Исключение.Параметры_Uint[0] = Длина_Буфера_32768_В_Символах;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Для гарантии завершаем строку null
			Буфер_32768[Длина_Буфера_32768_В_Символах - 1] = 0;




			// [in, out] lpdwSize - On success, receives the number of characters written to the buffer,
			// not including the null-terminating character
			// 
			// Если путь поместился в Буфер_32768 - возвращаем этот буфер
			// Для гарантии делаем эту дополнительную проверку

			if (Длина_Буфера_32768_В_Символах_И_Количество_Символов_Записанных_В_Буфер <= Длина_Буфера_32768_В_Символах - 1)
			{
				Закрыть_Описатель_Процесса();




				return
				Буфер_32768;
			}




			Процесс::Исключение Исключение;

			Исключение.Сообщение = L"Длина_Буфера_32768_В_Символах_И_Количество_Символов_Записанных_В_Буфер > Длина_Буфера_32768_В_Символах - 1";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Буфер_32768;

			Исключение.Параметры_Uint[0] = Длина_Буфера_32768_В_Символах_И_Количество_Символов_Записанных_В_Буфер;

			Исключение.Параметры_Uint[1] = Длина_Буфера_32768_В_Символах;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
		catch (...)
		{
			Закрыть_Описатель_Процесса();

			Освободить_Буфер_MAX_PATH();

			Освободить_Буфер_32768();

			throw;
		}
	}




	uint8
	Разрядность(readonly uint32 Id_Процесса)
	{
		Фреймворк::HANDLE
		Описатель_Процесса =
		null;




		#undef Закрыть_Описатель_Процесса

		#define Закрыть_Описатель_Процесса()												\
			if (Описатель_Процесса != null)													\
			{																				\
				readonly																	\
				Фреймворк::BOOL																\
				Результат =																	\
				Фреймворк::CloseHandle(Описатель_Процесса);									\
																							\
				if (!Результат)																\
				{																			\
					Процесс::Исключение Исключение;											\
																							\
					Исключение.Сообщение = L"Ошибка в CloseHandle(Описатель_Процесса)";		\
																							\
					Исключение.GetLastError = Фреймворк::GetLastError();					\
																							\
					Исключение.Параметры_Указатели[0] = Описатель_Процесса;					\
																							\
					Исключение.Файл = __FILEW__;											\
																							\
					Исключение.Номер_Строки = __LINE__;										\
																							\
					throw Исключение;														\
				}																			\
																							\
																							\
																							\
																							\
				Описатель_Процесса = null;													\
			}																				\




		try
		{
			Описатель_Процесса =
			Фреймворк::OpenProcess
			(
				PROCESS_QUERY_LIMITED_INFORMATION,		// [in] DWORD dwDesiredAccess
				FALSE,									// [in] BOOL  bInheritHandle
				Id_Процесса								// [in] DWORD dwProcessId
			);

			if (Описатель_Процесса == null)
			{
				Процесс::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в OpenProcess()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::USHORT
			Машина_Процесса;

			Фреймворк::USHORT
			Машина_Системы;




			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::IsWow64Process2
			(
				Описатель_Процесса,			// [in]            HANDLE hProcess
				&Машина_Процесса,			// [out]           USHORT * pProcessMachine
				&Машина_Системы				// [out, optional] USHORT * pNativeMachine
			);

			if (!Результат)
			{
				Процесс::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в IsWow64Process2()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Закрыть_Описатель_Процесса();




			Фреймворк::USHORT
			Машина;

			if (Машина_Процесса != IMAGE_FILE_MACHINE_UNKNOWN)
			{
				Машина =
				Машина_Процесса;
			}
			else
			{
				Машина =
				Машина_Системы;
			}




			// Intel 386
			if (Машина == IMAGE_FILE_MACHINE_I386)
			{
				return
				32;
			}

			// AMD64 (K8)
			if (Машина == IMAGE_FILE_MACHINE_AMD64)
			{
				return
				64;
			}

			// ARM Thumb-2 Little-Endian
			if (Машина == IMAGE_FILE_MACHINE_ARMNT)
			{
				return
				32;
			}

			// ARM64 Little-Endian
			if (Машина == IMAGE_FILE_MACHINE_ARM64)
			{
				return
				64;
			}




			Процесс::Исключение Исключение;

			Исключение.Сообщение = L"Неизвестная машина";

			Исключение.Параметры_Uint64[0] = Машина;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
		catch (...)
		{
			Закрыть_Описатель_Процесса();

			throw;
		}
	}
}
