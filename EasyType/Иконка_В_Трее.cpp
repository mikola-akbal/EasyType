namespace
Фреймворк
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




#include "Libraries\Журнал.h"
#include "Libraries\Строка.h"
#include "Libraries\Память.h"
#include "Libraries\Замок.h"
#include "Libraries\Семафор.h"




#include "..\Коммуникация\Коммуникация.h"




#include "EasyType.h"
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
		/// Длина буфера структуры Фреймворк::NOTIFYICONDATAW
		/// </summary>
		/// 
		/// <remarks>
		/// Длина структуры Фреймворк::NOTIFYICONDATAW в разных версиях shell32.dll:
		/// 
		/// length(Фреймворк::NOTIFYICONDATAW        ) = 976
		/// length(Фреймворк::NOTIFYICONDATAW_V3_SIZE) = 968
		/// length(Фреймворк::NOTIFYICONDATAW_V2_SIZE) = 952
		/// length(Фреймворк::NOTIFYICONDATAW_V1_SIZE) = 168
		/// </remarks>
		readonly
		uint32
		Длина_Буфера =
		1000;




		/* MSDN говорит, что с разными версиями shell32.dll нужно
		 * указывать соответствующую длину структуры Фреймворк::NOTIFYICONDATAW,
		 * чтобы не иметь ошибок
		*/
		static
		uint32
		длина =
		0;




		/// <summary>
		/// Возвращает длину структуры Фреймворк::NOTIFYICONDATAW в данной операционной системе
		/// </summary>
		static
		uint32
		Длина()
		{
			if (длина != 0)
			{
				return
				длина;
			}




			readonly
			Фреймворк::HMODULE
			Описатель_Модуля =
			Фреймворк::GetModuleHandleW(L"shell32.dll");

			if (Описатель_Модуля == null)
			{
				Иконка_В_Трее::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetModuleHandleW(shell32.dll)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			Фреймворк::DLLGETVERSIONPROC
			DllGetVersion =
			(Фреймворк::DLLGETVERSIONPROC)
			Фреймворк::GetProcAddress
			(
				Описатель_Модуля,
				"DllGetVersion"
			);

			if (DllGetVersion == null)
			{
				Иконка_В_Трее::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetProcAddress(DllGetVersion)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::DLLVERSIONINFO
			DllVersionInfo;

			Память::Обнулить(&DllVersionInfo, length(Фреймворк::DLLVERSIONINFO));

			DllVersionInfo.cbSize =
			length(Фреймворк::DLLVERSIONINFO);




			readonly
			Фреймворк::HRESULT
			Результат =
			DllGetVersion(&DllVersionInfo);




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
				Иконка_В_Трее::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в DllGetVersion()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint[0] = Результат;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			/*  |             Shell32.dll Version           |         cbSize          |
				-----------------------------------------------------------------------
				| 6.0.6 or higher (Windows Vista and later)	| length(Фреймворк::NOTIFYICONDATAW) |
				| 6.0 (Windows XP)	                        | Фреймворк::NOTIFYICONDATAW_V3_SIZE |
				| 5.0 (Windows 2000)                        | Фреймворк::NOTIFYICONDATAW_V2_SIZE |
				| Versions lower than 5.0                   | Фреймворк::NOTIFYICONDATAW_V1_SIZE |
			*/

			if (DllVersionInfo.dwMajorVersion > 6)
			{
				длина =
				length(Фреймворк::NOTIFYICONDATAW);
			}
			else if (DllVersionInfo.dwMajorVersion == 6)
			{
				if (DllVersionInfo.dwMinorVersion > 0)
				{
					длина =
					length(Фреймворк::NOTIFYICONDATAW);
				}
				// dwMinorVersion == 0
				else
				{
					if (DllVersionInfo.dwBuildNumber >= 6)
					{
						длина =
						length(Фреймворк::NOTIFYICONDATAW);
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
						#define NOTIFYICONDATAW_V3_SIZE_ ((uint32)(uint)(&(((Фреймворк::NOTIFYICONDATAW *)0)->hBalloonIcon)))

						длина =
						NOTIFYICONDATAW_V3_SIZE_;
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
				#define NOTIFYICONDATAW_V2_SIZE_ ((uint32)(uint)(&(((Фреймворк::NOTIFYICONDATAW *)0)->guidItem)))

				длина =
				NOTIFYICONDATAW_V2_SIZE_;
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
				#define NOTIFYICONDATAW_V1_SIZE_ ((uint32)(uint)(&(((Фреймворк::NOTIFYICONDATAW *)0)->szTip[64])))

				длина =
				NOTIFYICONDATAW_V1_SIZE_;
			}




			return
			длина;
		}
	}




	/// <summary>
	/// Флаг, показывающий создана ли иконка в трее
	/// </summary>
	static
	bool
	Создана =
	false;




	proc
	Создать()
	{
		if (Создана == true)
		{
			return;
		}




		byte
		Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Фреймворк::NOTIFYICONDATAW *
		readonly
		Tray_Icon_Data =
		(Фреймворк::NOTIFYICONDATAW *)
		Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;

		Tray_Icon_Data->uFlags = NIF_MESSAGE | NIF_TIP;

		Tray_Icon_Data->uCallbackMessage = Коммуникация::EasyType::Сообщение_Из_Трея;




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
		Фреймворк::BOOL
		Результат =
		Фреймворк::Shell_NotifyIconW(NIM_ADD, Tray_Icon_Data);

		if (!Результат)
		{
			Иконка_В_Трее::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_ADD)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создана =
		true;
	}




	proc
	Освободить()
	{
		if (Создана == false)
		{
			return;
		}




		byte
		Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Фреймворк::NOTIFYICONDATAW *
		readonly
		Tray_Icon_Data =
		(Фреймворк::NOTIFYICONDATAW *)
		Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;




		readonly
		Фреймворк::BOOL
		Результат =
		Shell_NotifyIconW(NIM_DELETE, Tray_Icon_Data);

		if (!Результат)
		{

			/*

				Возникает такая ошибка:

				Фреймворк::GetLastError() = 2147500037
				error_message = Unspecified error

				Это, видимо, из-за того, что клик по пункту меню "Закрыть" отправляет WM_CLOSE,
				и к моменту вызова этой функции окно уже бывает закрытым.


			*/

			readonly
			Фреймворк::DWORD
			Последняя_Ошибка =
			Фреймворк::GetLastError();

			if (Последняя_Ошибка == 2147500037)
			{
				// Не регистрируем
			}
			else
			{
				Иконка_В_Трее::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_DELETE)";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Uint64[0] = Последняя_Ошибка;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		Создана =
		false;
	}




	/// <summary>
	/// Текущая иконка
	/// </summary>
	static
	Фреймворк::HICON
	Текущая_Иконка =
	null;




	static
	proc
	Установить_При_Занятом_Семафоре(readonly Фреймворк::HICON Иконка)
	{
		// Иконка та же самая - устанавливать не нужно

		if (Иконка == Текущая_Иконка)
		{
			return;
		}




		byte
		Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		Память::Обнулить(Буфер_Структуры, Структура_NOTIFYICONDATAW::Длина_Буфера);




		Фреймворк::NOTIFYICONDATAW *
		readonly
		Tray_Icon_Data =
		(Фреймворк::NOTIFYICONDATAW *)
		Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Системное_Окно::Описатель;

		Tray_Icon_Data->uID = 0;

		Tray_Icon_Data->uFlags = NIF_ICON;

		Tray_Icon_Data->hIcon = Иконка;




		readonly
		Фреймворк::BOOL
		Результат =
		Shell_NotifyIconW(NIM_MODIFY, Tray_Icon_Data);

		if (!Результат)
		{
			readonly
			uint32
			Последняя_Ошибка =
			Фреймворк::GetLastError();




			/* Постоянно возникает следующая ошибка:
			*
			*  GetLastError() = 2147500037
			*  error_message = Unspecified error
			*
			*  Выяснение природы этой ошибки - слишком сложная задача :)
			*  Может, права доступа?
			*
			*  Ошибка загромождает файл ошибок - 45 MiB.
			*  Просто игнорируем.
			*/

			if (Последняя_Ошибка == 2147500037)
			{
				return;
			}




			/* Иногда возникает такая ошибка:
			* 
			*  GetLastError() = 1460
			*  Мнемоника ошибки = ERROR_TIMEOUT
			*  Описание ошибки (0x419) = Возврат из операции произошел из-за превышения времени ожидания.
			* 
			*  Вроде, работает и так :)
			*  Игнорируем.
			*/

			if (Последняя_Ошибка == 1460)
			{
				return;
			}




			Иконка_В_Трее::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в Shell_NotifyIconW(NIM_MODIFY)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uint64[0] = Последняя_Ошибка;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Текущая_Иконка =
		Иконка;
	}




	/// <summary>
	/// Исполнение только одним потоком
	/// </summary>
	namespace
	Исполнение_Только_Одним_Потоком
	{
		/// <summary>
		/// Замок создания Семафора
		/// </summary>
		static
		byte
		Замок_Создания_Семафора =
		Замок::Свободен;




		/// <summary>
		/// Семафор для исполнения только одним потоком
		/// </summary>
		static
		Семафор::Описатель
		Описатель_Семафора =
		null;




		/// <summary>
		/// Создаёт Семафор, если он ещё не создан
		/// </summary>
		static
		proc
		Создать_Семафор_Если_Он_Ещё_Не_Создан()
		{
			// Если Семафор уже создан - ничего не делаем
			if (Описатель_Семафора != null)
			{
				return;
			}




			Замок::Занять(&Замок_Создания_Семафора);

			try
			{
				// Создаём Семафор только в том случае, если он ещё не создан
				// Проверка в этом месте нужна потому, что Семафор к этому моменту мог быть создан конкурирующим потоком
				if (Описатель_Семафора == null)
				{
					Описатель_Семафора =
					Семафор::Создать();
				}




				Замок::Освободить(&Замок_Создания_Семафора);
			}
			catch (...)
			{
				Замок::Освободить(&Замок_Создания_Семафора);

				throw;
			}
		}
	}




	static
	proc
	Установить(readonly Фреймворк::HICON Иконка)
	{
		Исполнение_Только_Одним_Потоком::Создать_Семафор_Если_Он_Ещё_Не_Создан();




		Семафор::Занять(Исполнение_Только_Одним_Потоком::Описатель_Семафора);




		#undef Освободить_Семафор

		#define Освободить_Семафор() Семафор::Освободить(Исполнение_Только_Одним_Потоком::Описатель_Семафора);




		try
		{
			Установить_При_Занятом_Семафоре(Иконка);
		}
		catch (...)
		{
			Освободить_Семафор();

			throw;
		}




		Освободить_Семафор();
	}




	proc 
	Установить(readonly Фреймворк::HKL Раскладка_Клавиатуры)
	{
		// The low word contains a Language Identifier for the input language
		// and the high word contains a device handle to the physical layout of the keyboard.

		readonly
		uint16
		Id_Языка =
		(uint16)
		(uint)
		Раскладка_Клавиатуры;




		readonly
		uint8
		Id_Первичного_Языка =
		(uint8)
		Id_Языка;




		readonly
		uint8
		Id_Подъязыка =
		(uint8)
		(Id_Языка >> 8);




		readonly
		Фреймворк::HICON
		Иконка =
		Иконка_Раскладки::Получить
		(
			Id_Первичного_Языка,
			Id_Подъязыка
		);




		Установить(Иконка);
	}




	proc
	Установить_Неизвестную()
	{
		readonly
		Фреймворк::HICON
		Иконка =
		Иконка_Раскладки::Неизвестная();




		Установить(Иконка);
	}
}
