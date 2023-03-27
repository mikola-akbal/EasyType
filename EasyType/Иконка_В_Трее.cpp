#include "framework.h"

#include "..\Коммуникация\Коммуникация.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Иконка_В_Трее.h"
#include "Иконка_Раскладки.h"

#include "units\errors.h"
#include "units\strings.h"
#include "units\mutex.h"




namespace Иконка_В_Трее
{
	namespace Структура_NOTIFYICONDATAW
	{
		/// <summary>
		/// Длина буфера структуры NOTIFYICONDATAW
		/// </summary>
		/// 
		/// <remarks>
		/// Длина структуры NOTIFYICONDATAW в разных версиях shell32.dll:
		/// 
		/// sizeof(NOTIFYICONDATAW) = 976
		/// NOTIFYICONDATAW_V3_SIZE = 968
		/// NOTIFYICONDATAW_V2_SIZE = 952
		/// NOTIFYICONDATAW_V1_SIZE = 168
		/// </remarks>
		const uint32 Длина_Буфера = 1000;




		/* MSDN говорит, что с разными версиями shell32.dll нужно
		 * указывать соотвецтвующую длину структуры NOTIFYICONDATAW,
		 * чтобы не иметь ошибок
		*/
		static uint32 длина = 0;




		/// <summary>
		/// Возвращает длину структуры NOTIFYICONDATAW в данной операционной системе
		/// </summary>
		static uint32 Длина()
		{
			if (длина)
			{
				return длина;
			}




			HMODULE Описатель_Модуля = GetModuleHandleW(L"shell32.dll");

			if (!Описатель_Модуля)
			{
				error_last();

				error(L"Структура_NOTIFYICONDATAW::Длина() - error in GetModuleHandleW(L\"shell32.dll\")");

				return 0;
			}




			DLLGETVERSIONPROC DllGetVersion = (DLLGETVERSIONPROC)GetProcAddress(Описатель_Модуля, "DllGetVersion");

			if (!DllGetVersion)
			{
				error_last();

				error(L"Структура_NOTIFYICONDATAW::Длина() - error in GetProcAddress(\"DllGetVersion\")");

				return 0;
			}




			DLLVERSIONINFO DllVersionInfo;

			memset(&DllVersionInfo, 0, sizeof(DLLVERSIONINFO));

			DllVersionInfo.cbSize = sizeof(DLLVERSIONINFO);




			HRESULT Результат = DllGetVersion(&DllVersionInfo);

			if (Результат != S_OK)
			{
				error_code(Результат);

				error(L"Структура_NOTIFYICONDATAW::Длина() - error in DllGetVersion()");

				return 0;
			}




			/*  |             Shell32.dll Version           |         cbSize          |
				-----------------------------------------------------------------------
				| 6.0.6 or higher (Windows Vista and later)	| sizeof(NOTIFYICONDATAW) |
				| 6.0 (Windows XP)	                        | NOTIFYICONDATAW_V3_SIZE |
				| 5.0 (Windows 2000)                        | NOTIFYICONDATAW_V2_SIZE |
				| Versions lower than 5.0                   | NOTIFYICONDATAW_V1_SIZE |
			*/

			if (DllVersionInfo.dwMajorVersion > 6) {
				длина = sizeof(NOTIFYICONDATAW);
			}
			else if (DllVersionInfo.dwMajorVersion == 6) {
				if (DllVersionInfo.dwMinorVersion > 0) {
					длина = sizeof(NOTIFYICONDATAW);
				}
				// dwMinorVersion == 0
				else {
					if (DllVersionInfo.dwBuildNumber >= 6) {
						длина = sizeof(NOTIFYICONDATAW);
					}
					// Windows XP
					else {
						длина = NOTIFYICONDATAW_V3_SIZE;
					}
				}
			}
			// Windows 2000
			else if (DllVersionInfo.dwMajorVersion == 5) {
				длина = NOTIFYICONDATAW_V2_SIZE;
			}
			// Versions lower than 5.0
			else {
				длина = NOTIFYICONDATAW_V1_SIZE;
			}




			return длина;
		}
	}




	/// <summary>
	/// Создана ли иконка в трее
	/// </summary>
	static bool Создана = false;




	/// <summary>
	/// Мьютекс для установки иконки только одним потоком
	/// </summary>
	static mutex_handle Мьютекс = null;




	bool Создать()
	{
		if (Создана == true)
		{
			return true;
		}




		Мьютекс = mutex_create();

		if (Мьютекс == null)
		{
			error(L"Иконка_В_Трее::Создать() - error in mutex_create()");

			return false;
		}




		byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		memset(Буфер_Структуры, 0, Структура_NOTIFYICONDATAW::Длина_Буфера);




		NOTIFYICONDATAW * Tray_Icon_Data = (NOTIFYICONDATAW *)Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Окно_Коммуникации::Описатель;

		Tray_Icon_Data->uID = 0;

		Tray_Icon_Data->uFlags = NIF_MESSAGE | NIF_TIP;

		Tray_Icon_Data->uCallbackMessage = WM_СООБЩЕНИЕ_ИЗ_ТРЕЯ;

		const wchar_t * Tip = L"EasyType";

		Tray_Icon_Data->szTip[0] = 0;

		wchar_t_append(Tray_Icon_Data->szTip, sizeof(Tray_Icon_Data->szTip) / sizeof(wchar_t), Tip);




		if (!Shell_NotifyIconW(NIM_ADD, Tray_Icon_Data))
		{
			error_last();

			error(L"Иконка_В_Трее::Создать() - error in Shell_NotifyIconW(NIM_ADD)");

			return false;
		}




		Создана = true;

		return true;
	}




	proc Освободить()
	{
		if (Создана == false)
		{
			return;
		}




		if (!mutex_close(Мьютекс))
		{
			error(L"Иконка_В_Трее::Освободить() - error in mutex_close(Мьютекс)");
		}

		Мьютекс = null;




		byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

		memset(Буфер_Структуры, 0, Структура_NOTIFYICONDATAW::Длина_Буфера);




		NOTIFYICONDATAW * Tray_Icon_Data = (NOTIFYICONDATAW *)Буфер_Структуры;

		Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

		Tray_Icon_Data->hWnd = Окно_Коммуникации::Описатель;

		Tray_Icon_Data->uID = 0;




		BOOL Результат = Shell_NotifyIconW(NIM_DELETE, Tray_Icon_Data);

		if (Результат == FALSE)
		{

			/*

				Возникает такая ошибка:

				GetLastError() = 2147500037
				error_message = Unspecified error

				Это, видимо, из-за того, что клик по пункту меню "Закрыть" отправляет WM_CLOSE,
				и к моменту вызова этой функции окно уже бывает закрытым.


			*/

			DWORD Последняя_Ошибка = GetLastError();

			if (Последняя_Ошибка == 2147500037)
			{
				// Не регистрируем
			}
			else
			{
				error_last();

				error(L"Иконка_В_Трее::Освободить() - error in Shell_NotifyIconW(NIM_DELETE)");
			}
		}




		Создана = false;
	}




	/// <summary>
	/// Текущая иконка
	/// </summary>
	static HICON Текущая_Иконка = null;




	static
	proc
	Установить(HICON Иконка)
	{
		mutex_acquire_result Результат = mutex_acquire
		(
			Мьютекс,		// mutex_handle mutex
			5 * 1000		// const uint32 timeout - миллисекунды
		);

		if (Результат == mutex_acquire_error)
		{
			error(L"Иконка_В_Трее::Установить() - ошибка в mutex_acquire()");

			return;
		}

		if (Результат == mutex_acquire_timeout)
		{
			error(L"Иконка_В_Трее::Установить() - таймаут mutex_acquire()");

			return;
		}

		// mutex_acquire_success




		do
		{
			// Иконка та же самая - устанавливать не нужно
			if (Иконка == Текущая_Иконка)
			{
				break;
			}




			byte Буфер_Структуры[Структура_NOTIFYICONDATAW::Длина_Буфера];

			memset(Буфер_Структуры, 0, Структура_NOTIFYICONDATAW::Длина_Буфера);




			NOTIFYICONDATAW * Tray_Icon_Data = (NOTIFYICONDATAW *)Буфер_Структуры;

			Tray_Icon_Data->cbSize = Структура_NOTIFYICONDATAW::Длина();

			Tray_Icon_Data->hWnd = Окно_Коммуникации::Описатель;

			Tray_Icon_Data->uID = 0;

			Tray_Icon_Data->uFlags = NIF_ICON;

			Tray_Icon_Data->hIcon = Иконка;




			BOOL Результат = Shell_NotifyIconW(NIM_MODIFY, Tray_Icon_Data);

			if (Результат == FALSE)
			{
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

				uint32 Последняя_Ошибка = GetLastError();

				if (Последняя_Ошибка == 2147500037)
				{
					break;
				}




				error_last();

				error(L"Иконка_В_Трее::Установить() - error in Shell_NotifyIconW(NIM_MODIFY)");

				break;
			}




			Текущая_Иконка = Иконка;

		} while (false);




		mutex_release(Мьютекс);
	}




	proc Установить(HKL Раскладка_Клавиатуры)
	{
		uint8 Id_Первичного_Языка = (uint8)(uint)Раскладка_Клавиатуры;

		uint8 Id_Подъязыка = (uint8)((uint)Раскладка_Клавиатуры >> 8);




		HICON Иконка = Иконка_Раскладки::Получить(Id_Первичного_Языка, Id_Подъязыка);

		Установить(Иконка);
	}




	proc Установить_Неизвестную()
	{
		HICON Иконка = Иконка_Раскладки::Неизвестная();

		Установить(Иконка);
	}
}
