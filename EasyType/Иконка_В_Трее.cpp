#include "framework.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Иконка_В_Трее.h"
#include "Иконка_Языка.h"

#include "units\errors.h"
#include "units\strings.h"




static bool Создана = false;




/* Длина структуры NOTIFYICONDATAW в разных версиях shell32.dll:
 *
 * sizeof(NOTIFYICONDATAW) = 976
 * NOTIFYICONDATAW_V3_SIZE = 968
 * NOTIFYICONDATAW_V2_SIZE = 952
 * NOTIFYICONDATAW_V1_SIZE = 168
*/
#define Длина_Буфера_Структуры (1000)




/* MSDN говорит, что с разными версиями shell32.dll нужно
 * указывать соотвецтвующую длину структуры NOTIFYICONDATAW,
 * чтобы не иметь ошибок
*/
static uint32 Длина_Структуры = 0;




static uint32 Получить_Длину_Структуры() {
	if (Длина_Структуры) {
		return Длина_Структуры;
	}




	HMODULE ModuleHandle = GetModuleHandleW(L"shell32.dll");

	if (!ModuleHandle) {
		error_last();

		error(L"Получить_Длину_Структуры() - error in GetModuleHandleW(L\"shell32.dll\")");

		return 0;
	}




	DLLGETVERSIONPROC DllGetVersion = (DLLGETVERSIONPROC)GetProcAddress(ModuleHandle, "DllGetVersion");

	if (!DllGetVersion) {
		error_last();

		error(L"Получить_Длину_Структуры() - error in GetProcAddress(\"DllGetVersion\")");

		return 0;
	}




	DLLVERSIONINFO DllVersionInfo;

	memset(&DllVersionInfo, 0, sizeof(DLLVERSIONINFO));

	DllVersionInfo.cbSize = sizeof(DLLVERSIONINFO);




	HRESULT Result = DllGetVersion(&DllVersionInfo);

	if (Result != S_OK) {
		error_code(Result);

		error(L"Получить_Длину_Структуры() - error in DllGetVersion()");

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
		Длина_Структуры = sizeof(NOTIFYICONDATAW);
	}
	else if (DllVersionInfo.dwMajorVersion == 6) {
		if (DllVersionInfo.dwMinorVersion > 0) {
			Длина_Структуры = sizeof(NOTIFYICONDATAW);
		}
		// dwMinorVersion == 0
		else {
			if (DllVersionInfo.dwBuildNumber >= 6) {
				Длина_Структуры = sizeof(NOTIFYICONDATAW);
			}
			// Windows XP
			else {
				Длина_Структуры = NOTIFYICONDATAW_V3_SIZE;
			}
		}
	}
	// Windows 2000
	else if (DllVersionInfo.dwMajorVersion == 5) {
		Длина_Структуры = NOTIFYICONDATAW_V2_SIZE;
	}
	// Versions lower than 5.0
	else {
		Длина_Структуры = NOTIFYICONDATAW_V1_SIZE;
	}




	return Длина_Структуры;
}




bool Создать_Иконку_В_Трее() {
	if (Создана) return true;

	byte Буфер_Структуры[Длина_Буфера_Структуры];
	memset(Буфер_Структуры, 0, Длина_Буфера_Структуры);

	NOTIFYICONDATAW * TrayIconData = (NOTIFYICONDATAW *)Буфер_Структуры;

	TrayIconData->cbSize = Получить_Длину_Структуры();

	TrayIconData->hWnd = Описатель_Окна_Коммуникации;
	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	TrayIconData->uFlags = NIF_MESSAGE | NIF_TIP;

	TrayIconData->uCallbackMessage = WM_EASY_TYPE_CALLBACK_MESSAGE;

	const wchar_t * Tip = L"EasyType";

	TrayIconData->szTip[0] = 0;

	wchar_t_append(TrayIconData->szTip, sizeof(TrayIconData->szTip) / sizeof(wchar_t), Tip);

	if (!Shell_NotifyIconW(NIM_ADD, TrayIconData)) {
		error_last();

		error(L"Создать_Иконку_В_Трее() - error in Shell_NotifyIconW(NIM_ADD)");

		return false;
	}

	Создана = true;

	return true;
}




proc Освободить_Иконку_В_Трее() {
	if (!Создана) return;

	byte Буфер_Структуры[Длина_Буфера_Структуры];

	memset(Буфер_Структуры, 0, Длина_Буфера_Структуры);

	NOTIFYICONDATAW * Tray_Icon_Data = (NOTIFYICONDATAW *)Буфер_Структуры;

	Tray_Icon_Data->cbSize = Получить_Длину_Структуры();

	Tray_Icon_Data->hWnd = Описатель_Окна_Коммуникации;
	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	if (!Shell_NotifyIconW(NIM_DELETE, Tray_Icon_Data)) {

		/* Однажды возникла такая ошибка
		 * 
		 * GetLastError() = 2147500037
		 * error_message = Unspecified error
		 * Освободить_Иконку_В_Трее() - error in Shell_NotifyIconW(NIM_DELETE)
		*/

		error_last();

		error(L"Освободить_Иконку_В_Трее() - error in Shell_NotifyIconW(NIM_DELETE)");
	}

	Создана = false;
}




static uint8 Icon_Primary_Language_Id = LANG_NEUTRAL;

static uint8 Icon_Sublanguage_Id = SUBLANG_NEUTRAL;




proc Обновить_Иконку_В_Трее(HKL Раскладка_Клавиатуры) {
	uint8 PrimaryLanguageId = (uint8)(uint)Раскладка_Клавиатуры;

	uint8 SublanguageId = (uint8)((uint)Раскладка_Клавиатуры >> 8);

	if (PrimaryLanguageId == Icon_Primary_Language_Id && SublanguageId == Icon_Sublanguage_Id) {
		return;
	}




	byte Буфер_Структуры[Длина_Буфера_Структуры];

	memset(Буфер_Структуры, 0, Длина_Буфера_Структуры);

	NOTIFYICONDATAW * TrayIconData = (NOTIFYICONDATAW *)Буфер_Структуры;

	TrayIconData->cbSize = Получить_Длину_Структуры();

	TrayIconData->hWnd = Описатель_Окна_Коммуникации;

	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	TrayIconData->uFlags = NIF_ICON;

	TrayIconData->hIcon = Получить_Иконку_Языка(PrimaryLanguageId, SublanguageId);

	if (!Shell_NotifyIconW(NIM_MODIFY, TrayIconData)) {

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

		if(Последняя_Ошибка == 2147500037)
		{
			return;
		}




		error_last();

		error(L"Обновить_Иконку_В_Трее() - error in Shell_NotifyIconW(NIM_MODIFY)");

		return;
	}




	Icon_Primary_Language_Id = PrimaryLanguageId;

	Icon_Sublanguage_Id = SublanguageId;
}
