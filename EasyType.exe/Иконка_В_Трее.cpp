namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Shlwapi_H

		#define Shlwapi_H

		#include <shlwapi.h>

	#endif




	#ifndef Shellapi_H

		#define Shellapi_H

		#include <shellapi.h>

	#endif
}




#include "Units\Журнал.h"
#include "Units\Строка.h"
#include "Units\Байтовый_Замок.h"
#include "Units\Критическая_Секция.h"




#include "EasyType.exe.h"
#include "Системное_Окно.h"
#include "Иконка_В_Трее.h"
#include "Иконка_Раскладки.h"




namespace
Иконка_В_Трее
{
	/// <summary>
	/// Структура NOTIFYICONDATAW
	/// </summary>
	namespace
	Структура_NOTIFYICONDATAW
	{
		/// <summary>
		/// Длина буфера структуры Framework::NOTIFYICONDATAW
		/// </summary>
		/// 
		/// <remarks>
		/// Длина структуры Framework::NOTIFYICONDATAW в разных версиях shell32.dll:
		/// 
		/// length(Framework::NOTIFYICONDATAW        ) = 976
		/// length(Framework::NOTIFYICONDATAW_V3_SIZE) = 968
		/// length(Framework::NOTIFYICONDATAW_V2_SIZE) = 952
		/// length(Framework::NOTIFYICONDATAW_V1_SIZE) = 168
		/// </remarks>
		readonly
		uint32
		Длина_Буфера = 1000;




		/* MSDN говорит, что с разными версиями shell32.dll нужно
		 * указывать соответствующую длину структуры Framework::NOTIFYICONDATAW,
		 * чтобы не иметь ошибок
		*/
		static
		uint32
		длина = 0;




		/// <summary>
		/// Возвращает длину структуры Framework::NOTIFYICONDATAW в данной операционной системе
		/// </summary>
		static
		uint32
		Длина()
		{
			if (длина != 0)
			{
				return длина;
			}




			Framework::HMODULE Описатель_Модуля = Framework::GetModuleHandleW(L"shell32.dll");

			if (Описатель_Модуля == null)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetModuleHandleW(shell32.dll)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Framework::DLLGETVERSIONPROC DllGetVersion = (Framework::DLLGETVERSIONPROC)Framework::GetProcAddress(Описатель_Модуля, "DllGetVersion");

			if (DllGetVersion == null)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetProcAddress(DllGetVersion)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Framework::DLLVERSIONINFO DllVersionInfo;

			Память::Обнулить(&DllVersionInfo, length(Framework::DLLVERSIONINFO));

			DllVersionInfo.cbSize = length(Framework::DLLVERSIONINFO);




			Framework::HRESULT Результат = DllGetVersion(&DllVersionInfo);




			/// <summary>
			/// S_OK
			/// </summary>
			/// 
			/// <remarks>
			/// winerror.h:
			/// 
			/// #define S_OK ((HRESULT)0L)
			/// </remarks>
			#define S_OK_ (0)




			if (Результат != S_OK_)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в DllGetVersion()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			/*  |             Shell32.dll Version           |         cbSize          |
				-----------------------------------------------------------------------
				| 6.0.6 or higher (Windows Vista and later)	| length(Framework::NOTIFYICONDATAW) |
				| 6.0 (Windows XP)	                        | Framework::NOTIFYICONDATAW_V3_SIZE |
				| 5.0 (Windows 2000)                        | Framework::NOTIFYICONDATAW_V2_SIZE |
				| Versions lower than 5.0                   | Framework::NOTIFYICONDATAW_V1_SIZE |
			*/

			if (DllVersionInfo.dwMajorVersion > 6)
			{
				длина = length(Framework::NOTIFYICONDATAW);
			}
			else if (DllVersionInfo.dwMajorVersion == 6)
			{
				if (DllVersionInfo.dwMinorVersion > 0)
				{
					длина = length(Framework::NOTIFYICONDATAW);
				}
				// dwMinorVersion == 0
				else
				{
					if (DllVersionInfo.dwBuildNumber >= 6)
					{
						длина = length(Framework::NOTIFYICONDATAW);
					}
					// Windows XP
					else
					{
						/// <summary>
						/// NOTIFYICONDATAW_V3_SIZE
						/// </summary>
						/// 
						/// <remarks>
						/// shellapi.h:
						/// 
						/// #define NOTIFYICONDATAW_V3_SIZE     FIELD_OFFSET(NOTIFYICONDATAW, hBalloonIcon)
						/// </remarks>
						#define NOTIFYICONDATAW_V3_SIZE_ ((uint32)(uint)(&(((Framework::NOTIFYICONDATAW *)0)->hBalloonIcon)))

						длина = NOTIFYICONDATAW_V3_SIZE_;
					}
				}
			}
			// Windows 2000
			else if (DllVersionInfo.dwMajorVersion == 5)
			{
				/// <summary>
				/// NOTIFYICONDATAW_V2_SIZE
				/// </summary>
				/// 
				/// <remarks>
				/// shellapi.h:
				/// 
				/// #define NOTIFYICONDATAW_V2_SIZE     FIELD_OFFSET(NOTIFYICONDATAW, guidItem)
				/// </remarks>
				#define NOTIFYICONDATAW_V2_SIZE_ ((uint32)(uint)(&(((Framework::NOTIFYICONDATAW *)0)->guidItem)))

				длина = NOTIFYICONDATAW_V2_SIZE_;
			}
			// Versions lower than 5.0
			else
			{
				/// <summary>
				/// NOTIFYICONDATAW_V1_SIZE
				/// </summary>
				/// 
				/// <remarks>
				/// shellapi.h:
				/// 
				/// #define NOTIFYICONDATAW_V1_SIZE     FIELD_OFFSET(NOTIFYICONDATAW, szTip[64])
				/// </remarks>
				#define NOTIFYICONDATAW_V1_SIZE_ ((uint32)(uint)(&(((Framework::NOTIFYICONDATAW *)0)->szTip[64])))

				длина = NOTIFYICONDATAW_V1_SIZE_;
			}




			return длина;
		}
	}




	/// <summary>
	/// Флаг, показывающий создана ли иконка в трее
	/// </summary>
	static
	bool
	Создана = false;




	proc
	Создать()
	{
		if (Создана == true)
		{
			return;
		}




		byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Framework::NOTIFYICONDATAW *
		readonly
		Tray_Icon_Data =
		(Framework::NOTIFYICONDATAW *)
		Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;

		Tray_Icon_Data->uFlags = NIF_MESSAGE | NIF_TIP;

		Tray_Icon_Data->uCallbackMessage = WM_Сообщение_Из_Трея;




		readonly
		uni_16_le *
		Tip =
		L"EasyType";

		Tray_Icon_Data->szTip[0] = 0;

		Строка::Uni_16_Le::Добавить_В_Конец
		(
			Tray_Icon_Data->szTip,									// uni_16_le * readonly Назначение
			length(Tray_Icon_Data->szTip) / length(uni_16_le),		// readonly uint Длина_Буфера_Назначения_В_Символах
			Tip														// readonly uni_16_le * readonly Добавить_В_Конец
		);




		readonly
		Framework::BOOL
		Результат =
		Framework::Shell_NotifyIconW(NIM_ADD, Tray_Icon_Data);

		if (!Результат)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_ADD)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создана = true;
	}




	proc
	Освободить()
	{
		if (Создана == false)
		{
			return;
		}




		byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Framework::NOTIFYICONDATAW * Tray_Icon_Data = (Framework::NOTIFYICONDATAW *)Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;




		Framework::BOOL Результат = Shell_NotifyIconW(NIM_DELETE, Tray_Icon_Data);

		if (!Результат)
		{

			/*

				Возникает такая ошибка:

				Framework::GetLastError() = 2147500037
				error_message = Unspecified error

				Это, видимо, из-за того, что клик по пункту меню "Закрыть" отправляет WM_CLOSE,
				и к моменту вызова этой функции окно уже бывает закрытым.


			*/

			Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

			if (Последняя_Ошибка == 2147500037)
			{
				// Не регистрируем
			}
			else
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_DELETE)";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Uint64[0] = Последняя_Ошибка;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		Создана = false;
	}




	/// <summary>
	/// Текущая иконка
	/// </summary>
	static
	Framework::HICON
	Текущая_Иконка = null;




	static
	proc
	Установить_При_Занятой_Критической_Секции(readonly Framework::HICON Иконка)
	{
		// Иконка та же самая - устанавливать не нужно

		if (Иконка == Текущая_Иконка)
		{
			return;
		}




		byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Framework::NOTIFYICONDATAW *
		readonly
		Tray_Icon_Data =
		(Framework::NOTIFYICONDATAW *)
		Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;

		Tray_Icon_Data->uFlags = NIF_ICON;

		Tray_Icon_Data->hIcon = Иконка;




		readonly
		Framework::BOOL
		Результат =
		Shell_NotifyIconW(NIM_MODIFY, Tray_Icon_Data);

		if (!Результат)
		{
			/* Постоянно возникает следующая ошибка:
			*
			*  Framework::GetLastError() = 2147500037
			*  error_message = Unspecified error
			*
			*  Выяснение природы этой ошибки - слишком сложная задача :)
			*  Может, права доступа?
			*
			*  Ошибка загромождает файл ошибок - 45 MiB.
			*  Просто игнорируем.
			*/

			readonly
			uint32
			Последняя_Ошибка =
			Framework::GetLastError();

			if (Последняя_Ошибка == 2147500037)
			{
				return;
			}




			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_MODIFY)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uint64[0] = Последняя_Ошибка;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Текущая_Иконка = Иконка;
	}




	/// <summary>
	/// Критическая секция для установки иконки только одним потоком
	/// </summary>
	static
	::Критическая_Секция::Тело
	Критическая_Секция;




	static
	proc
	Инициализировать_Критическую_Секцию()
	{
		::Критическая_Секция::Инициализировать(&Критическая_Секция, 100);
	}




	/// <summary>
	/// Инициализация
	/// </summary>
	namespace Инициализация
	{
		/// <summary>
		/// Байтовый замок инициализации
		/// </summary>
		static
		byte
		Байтовый_Замок =
		::Байтовый_Замок::Свободен;




		/// <summary>
		/// Флаг, показывающий, что инициализация выполнена
		/// </summary>
		static
		bool
		Выполнена = false;




		/// <summary>
		/// Инициализация, которая требуется модулю
		/// </summary>
		static
		proc
		Инициализировать()
		{
			Инициализировать_Критическую_Секцию();
		}




		/// <summary>
		/// Выполняет инициализацию, занимая байтовый замок
		/// </summary>
		static
		proc
		Выполнить()
		{
			Байтовый_Замок::Занять(&Байтовый_Замок);

			try
			{
				if (Выполнена == false)
				{
					Инициализировать();

					Выполнена = true;
				}




				Байтовый_Замок::Освободить(&Байтовый_Замок);
			}
			catch (...)
			{
				Байтовый_Замок::Освободить(&Байтовый_Замок);

				throw;
			}
		}




		/// <summary>
		/// Выполняет инициализацию, если она ещё не сделана
		/// </summary>
		static
		proc
		Выполнить_Если_Не_Сделана()
		{
			if (Выполнена == true)
			{
				return;
			}




			Выполнить();
		}
	}




	static
	proc
	Установить(readonly Framework::HICON Иконка)
	{
		Инициализация::Выполнить_Если_Не_Сделана();




		::Критическая_Секция::Занять(&Критическая_Секция);




		#define Освободить_Критическую_Секцию() ::Критическая_Секция::Освободить(&Критическая_Секция);




		try
		{
			Установить_При_Занятой_Критической_Секции(Иконка);
		}
		catch (...)
		{
			Освободить_Критическую_Секцию();

			throw;
		}




		Освободить_Критическую_Секцию();
	}




	proc 
	Установить(readonly uint32 Раскладка_Клавиатуры)
	{
		// The low word contains a Language Identifier for the input language
		// and the high word contains a device handle to the physical layout of the keyboard.

		readonly
		uint16
		Id_Языка =
		(uint16)Раскладка_Клавиатуры;




		readonly
		uint8
		Id_Первичного_Языка =
		(uint8)Id_Языка;




		readonly
		uint8
		Id_Подъязыка =
		(uint8)(Id_Языка >> 8);




		readonly
		Framework::HICON
		Иконка =
		Иконка_Раскладки::Получить(Id_Первичного_Языка, Id_Подъязыка);




		Установить(Иконка);
	}




	proc
	Установить_Неизвестную()
	{
		readonly
		Framework::HICON
		Иконка =
		Иконка_Раскладки::Неизвестная();




		Установить(Иконка);
	}
}
