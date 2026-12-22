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




#include "Реестр.h"




/// <summary>
/// То же, что HKEY_CLASSES_ROOT
/// </summary>
/// 
/// <remarks>
/// winreg.h:
/// 
/// #define HKEY_CLASSES_ROOT (( HKEY ) (ULONG_PTR)((LONG)0x80000000) )
/// </remarks>
#define HKEY_CLASSES_ROOT_ (( Фреймворк::HKEY ) (Фреймворк::ULONG_PTR)((Фреймворк::LONG)0x80000000) )




/// <summary>
/// То же, что HKEY_CURRENT_USER
/// </summary>
/// 
/// <remarks>
/// winreg.h:
/// 
/// #define HKEY_CURRENT_USER (( HKEY ) (ULONG_PTR)((LONG)0x80000001) )
/// </remarks>
#define HKEY_CURRENT_USER_ (( Фреймворк::HKEY ) (Фреймворк::ULONG_PTR)((Фреймворк::LONG)0x80000001) )




/// <summary>
/// То же, что HKEY_LOCAL_MACHINE
/// </summary>
/// 
/// <remarks>
/// winreg.h:
/// 
/// #define HKEY_LOCAL_MACHINE (( HKEY ) (ULONG_PTR)((LONG)0x80000002) )
/// </remarks>
#define HKEY_LOCAL_MACHINE_ (( Фреймворк::HKEY ) (Фреймворк::ULONG_PTR)((Фреймворк::LONG)0x80000002) )




/// <summary>
/// То же, что HKEY_USERS
/// </summary>
/// 
/// <remarks>
/// winreg.h:
/// 
/// #define HKEY_USERS (( HKEY ) (ULONG_PTR)((LONG)0x80000003) )
/// </remarks>
#define HKEY_USERS_ (( Фреймворк::HKEY ) (Фреймворк::ULONG_PTR)((Фреймворк::LONG)0x80000003) )




/// <summary>
/// То же, что HKEY_CURRENT_CONFIG
/// </summary>
/// 
/// <remarks>
/// winreg.h:
/// 
/// #define HKEY_CURRENT_CONFIG (( HKEY ) (ULONG_PTR)((LONG)0x80000005) )
/// </remarks>
#define HKEY_CURRENT_CONFIG_ (( Фреймворк::HKEY ) (Фреймворк::ULONG_PTR)((Фреймворк::LONG)0x80000005) )




namespace
Реестр
{
	static
	Фреймворк::HKEY
	Корень_В_HKEY(readonly uint8 Корень)
	{
		branch (Корень)
		{
			equal Реестр::Корень::Classes_Root :		return HKEY_CLASSES_ROOT_;

			equal Реестр::Корень::Current_User :		return HKEY_CURRENT_USER_;

			equal Реестр::Корень::Local_Machine :		return HKEY_LOCAL_MACHINE_;

			equal Реестр::Корень::Users :				return HKEY_USERS_;

			equal Реестр::Корень::Current_Config :		return HKEY_CURRENT_CONFIG_;

			other :
			{
				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Неизвестный корень";

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}
	}




	uint32
	Прочитать_DWORD
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения
	)
	{
		if (Путь_Ключа == null)
		{
			Реестр::Исключение Исключение;

			Исключение.Сообщение = L"Путь_Ключа == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Имя_Значения == null)
		{
			Реестр::Исключение Исключение;

			Исключение.Сообщение = L"Имя_Значения == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Фреймворк::HKEY
		HKEY_Корня =
		Корень_В_HKEY(Корень);




		Фреймворк::HKEY
		Описатель_Ключа =
		null;




		#undef Закрыть_Описатель_Ключа

		#define Закрыть_Описатель_Ключа()												\
			if (Описатель_Ключа != null)												\
			{																			\
				readonly																\
				Фреймворк::LSTATUS														\
				Результат =																\
				Фреймворк::RegCloseKey(Описатель_Ключа);								\
																						\
				if (Результат != ERROR_SUCCESS)											\
				{																		\
					Реестр::Исключение Исключение;										\
																						\
					Исключение.Сообщение = L"Ошибка в RegCloseKey()";					\
																						\
					Исключение.Код_Ошибки = Результат;									\
																						\
					Исключение.Параметры_Указатели[0] = Описатель_Ключа;				\
																						\
					Исключение.Параметры_Uint64[0] = Корень;							\
																						\
					Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;						\
																						\
					Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;					\
																						\
					Исключение.Файл = __FILEW__;										\
																						\
					Исключение.Номер_Строки = __LINE__;									\
																						\
					throw Исключение;													\
				}																		\
																						\
																						\
																						\
																						\
				Описатель_Ключа = null;													\
			}																			\




		try
		{
			Фреймворк::LSTATUS
			Результат =
			Фреймворк::RegOpenKeyExW
			(
				HKEY_Корня,				// [in]           HKEY    hKey
				Путь_Ключа,				// [in, optional] LPCWSTR lpSubKey
				0,						// [in]           DWORD   ulOptions
				KEY_QUERY_VALUE,		// [in]           REGSAM  samDesired
				&Описатель_Ключа		// [out]          PHKEY   phkResult
			);




			if (Результат != ERROR_SUCCESS)
			{
				if (Результат == ERROR_PATH_NOT_FOUND ||
					Результат == ERROR_FILE_NOT_FOUND)
				{
					Ключ_Не_Найден Ключ_Не_Найден;

					Ключ_Не_Найден.Код_Ошибки = Результат;

					Ключ_Не_Найден.Параметры_Uint64[0] = Корень;

					Ключ_Не_Найден.Параметры_Uni_16_Le[0] = Путь_Ключа;

					Ключ_Не_Найден.Файл = __FILEW__;

					Ключ_Не_Найден.Номер_Строки = __LINE__;

					throw Ключ_Не_Найден;
				}




				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RegOpenKeyExW()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::DWORD
			Тип_Данных;

			Фреймворк::DWORD
			Данные;

			Фреймворк::DWORD
			Длина_Данных =
			length(Фреймворк::DWORD);




			Результат =
			Фреймворк::RegQueryValueExW
			(
				Описатель_Ключа,		// [in]                HKEY    hKey
				Имя_Значения,			// [in, optional]      LPCWSTR lpValueName
				null,					//                     LPDWORD lpReserved
				&Тип_Данных,			// [out, optional]     LPDWORD lpType
				(byte *)&Данные,		// [out, optional]     LPBYTE  lpData
				&Длина_Данных			// [in, out, optional] LPDWORD lpcbData
			);




			if (Результат != ERROR_SUCCESS)
			{
				if (Результат == ERROR_PATH_NOT_FOUND ||
					Результат == ERROR_FILE_NOT_FOUND)
				{
					Реестр::Значение_Не_Найдено Значение_Не_Найдено;

					Значение_Не_Найдено.Код_Ошибки = Результат;

					Значение_Не_Найдено.Параметры_Uint64[0] = Корень;

					Значение_Не_Найдено.Параметры_Uni_16_Le[0] = Путь_Ключа;

					Значение_Не_Найдено.Параметры_Uni_16_Le[1] = Имя_Значения;

					Значение_Не_Найдено.Файл = __FILEW__;

					Значение_Не_Найдено.Номер_Строки = __LINE__;

					throw Значение_Не_Найдено;
				}




				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RegQueryValueExW()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			if (Тип_Данных != REG_DWORD)
			{
				Реестр::Несоответствие_Типа_Данных Несоответствие_Типа_Данных;

				Несоответствие_Типа_Данных.Параметры_Uint64[0] = Корень;

				Несоответствие_Типа_Данных.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Несоответствие_Типа_Данных.Параметры_Uni_16_Le[1] = Имя_Значения;

				Несоответствие_Типа_Данных.Параметры_Uint64[1] = Тип_Данных;

				Несоответствие_Типа_Данных.Файл = __FILEW__;

				Несоответствие_Типа_Данных.Номер_Строки = __LINE__;

				throw Несоответствие_Типа_Данных;
			}




			if (Длина_Данных != length(Фреймворк::DWORD))
			{
				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Длина данных не равна 4 байтам - так быть не должно";

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;

				Исключение.Параметры_Uint64[1] = Длина_Данных;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Закрыть_Описатель_Ключа();




			return
			Данные;
		}
		catch (...)
		{
			Закрыть_Описатель_Ключа();

			throw;
		}
	}




	proc
	Записать_DWORD
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения,
		readonly uint32 Значение
	)
	{
		if (Путь_Ключа == null)
		{
			Реестр::Исключение Исключение;

			Исключение.Сообщение = L"Путь_Ключа == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Имя_Значения == null)
		{
			Реестр::Исключение Исключение;

			Исключение.Сообщение = L"Имя_Значения == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Фреймворк::HKEY
		HKEY_Корня =
		Корень_В_HKEY(Корень);




		Фреймворк::HKEY
		Описатель_Ключа =
		null;




		#undef Закрыть_Описатель_Ключа

		#define Закрыть_Описатель_Ключа()												\
			if (Описатель_Ключа != null)												\
			{																			\
				readonly																\
				Фреймворк::LSTATUS														\
				Результат =																\
				Фреймворк::RegCloseKey(Описатель_Ключа);								\
																						\
				if (Результат != ERROR_SUCCESS)											\
				{																		\
					Реестр::Исключение Исключение;										\
																						\
					Исключение.Сообщение = L"Ошибка в RegCloseKey()";					\
																						\
					Исключение.Код_Ошибки = Результат;									\
																						\
					Исключение.Параметры_Указатели[0] = Описатель_Ключа;				\
																						\
					Исключение.Параметры_Uint64[0] = Корень;							\
																						\
					Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;						\
																						\
					Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;					\
																						\
					Исключение.Файл = __FILEW__;										\
																						\
					Исключение.Номер_Строки = __LINE__;									\
																						\
					throw Исключение;													\
				}																		\
																						\
																						\
																						\
																						\
				Описатель_Ключа = null;													\
			}																			\




		try
		{
			Фреймворк::LSTATUS
			Результат =
			Фреймворк::RegCreateKeyExW
			(
				HKEY_Корня,								// [in]            HKEY                        hKey
				Путь_Ключа,								// [in]            LPCWSTR                     lpSubKey
				0,										//                 DWORD                       Reserved
				null,									// [in, optional]  LPWSTR                      lpClass
				REG_OPTION_NON_VOLATILE,				// [in]            DWORD                       dwOptions
				KEY_CREATE_SUB_KEY | KEY_SET_VALUE,		// [in]            REGSAM                      samDesired
				null,									// [in, optional]  const LPSECURITY_ATTRIBUTES lpSecurityAttributes
				&Описатель_Ключа,						// [out]           PHKEY                       phkResult
				null									// [out, optional] LPDWORD                     lpdwDisposition
			);




			if (Результат != ERROR_SUCCESS)
			{
				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RegCreateKeyExW()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Результат =
			Фреймворк::RegSetValueExW
			(
				Описатель_Ключа,		// [in]           HKEY         hKey
				Имя_Значения,			// [in, optional] LPCWSTR      lpValueName
				0,						//                DWORD        Reserved
				REG_DWORD,				// [in]           DWORD        dwType
				(byte *)&Значение,		// [in]           const BYTE * lpData
				length(uint32)			// [in]           DWORD        cbData
			);




			if (Результат != ERROR_SUCCESS)
			{
				Реестр::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RegSetValueExW()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Uint64[0] = Корень;

				Исключение.Параметры_Uni_16_Le[0] = Путь_Ключа;

				Исключение.Параметры_Uni_16_Le[1] = Имя_Значения;

				Исключение.Параметры_Uint64[1] = Значение;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Закрыть_Описатель_Ключа();
		}
		catch (...)
		{
			Закрыть_Описатель_Ключа();

			throw;
		}
	}
}
