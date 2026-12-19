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
	// То же, что и S_OK
	// 
	// winerror.h:
	// 
	// #define S_OK ((HRESULT)0L)
	#define S_OK_ (0)




	// То же, что и S_FALSE
	// 
	// winerror.h:
	// 
	// #define S_FALSE ((HRESULT)1L)
	#define S_FALSE_ (1)




	// То же, что и RPC_E_CHANGED_MODE
	// 
	// winerror.h:
	// 
	// #define RPC_E_CHANGED_MODE _HRESULT_TYPEDEF_(0x80010106L)
	#define RPC_E_CHANGED_MODE_ (0x80010106L)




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




		// The COM library was initialized successfully on this thread
		if (Результат == S_OK_)
		{
			return
			true;
		}

		// The COM library is already initialized on this thread
		if (Результат == S_FALSE_)
		{
			return
			true;
		}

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
}
