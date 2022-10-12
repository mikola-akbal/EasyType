#include "framework.h"

#include "EasyType.h"
#include "Notify.Window.h"
#include "Tray.Icon.h"
#include "Language.Icon.h"

#include "units\errors.h"
#include "units\strings.h"

static bool Created = false;




/* Длина структуры NOTIFYICONDATAW в разных версиях shell32.dll:
 *
 * sizeof(NOTIFYICONDATAW) = 976
 * NOTIFYICONDATAW_V3_SIZE = 968
 * NOTIFYICONDATAW_V2_SIZE = 952
 * NOTIFYICONDATAW_V1_SIZE = 168
*/
#define StructureBufferLength (1000)




/* MSDN говорит, что с разными версиями shell32.dll нужно
 * указывать соотвецтвующую длину структуры NOTIFYICONDATAW,
 * чтобы не иметь ошибок
*/
static uint32 StructureLength = 0;




static uint32 GetStructureLength() {
	if (StructureLength) {
		return StructureLength;
	}

	HMODULE ModuleHandle = GetModuleHandleW(L"shell32.dll");
	if (!ModuleHandle) {
		error_last();
		error("GetStructureLength() - error in GetModuleHandleW(L\"shell32.dll\")");
		return 0;
	}

	DLLGETVERSIONPROC DllGetVersion = (DLLGETVERSIONPROC)GetProcAddress(ModuleHandle, "DllGetVersion");
	if (!DllGetVersion) {
		error_last();
		error("GetStructureLength() - error in GetProcAddress(\"DllGetVersion\")");
		return 0;
	}

	DLLVERSIONINFO DllVersionInfo;
	memset(&DllVersionInfo, 0, sizeof(DLLVERSIONINFO));
	DllVersionInfo.cbSize = sizeof(DLLVERSIONINFO);

	HRESULT Result = DllGetVersion(&DllVersionInfo);
	if (Result != S_OK) {
		error_code(Result);
		error("GetStructureLength() - error in DllGetVersion()");
		return 0;
	}

	/*  |             Shell32.dll Version           |         cbSize         |
		----------------------------------------------------------------------
		| 6.0.6 or higher (Windows Vista and later)	| sizeof(NOTIFYICONDATA) |
		| 6.0 (Windows XP)	                        | NOTIFYICONDATAW_V3_SIZE |
		| 5.0 (Windows 2000)                        | NOTIFYICONDATAW_V2_SIZE |
		| Versions lower than 5.0                   | NOTIFYICONDATAW_V1_SIZE |
	*/

	if (DllVersionInfo.dwMajorVersion > 6) {
		StructureLength = sizeof(NOTIFYICONDATAW);
	}
	else if (DllVersionInfo.dwMajorVersion == 6) {
		if (DllVersionInfo.dwMinorVersion > 0) {
			StructureLength = sizeof(NOTIFYICONDATAW);
		}
		// dwMinorVersion == 0
		else {
			if (DllVersionInfo.dwBuildNumber >= 6) {
				StructureLength = sizeof(NOTIFYICONDATAW);
			}
			// Windows XP
			else {
				StructureLength = NOTIFYICONDATAW_V3_SIZE;
			}
		}
	}
	// Windows 2000
	else if (DllVersionInfo.dwMajorVersion == 5) {
		StructureLength = NOTIFYICONDATAW_V2_SIZE;
	}
	// Versions lower than 5.0
	else {
		StructureLength = NOTIFYICONDATAW_V1_SIZE;
	}

	return StructureLength;
}




bool Tray_Icon_Create() {
	if (Created) return true;

	byte StructureBuffer[StructureBufferLength];
	memset(StructureBuffer, 0, StructureBufferLength);

	NOTIFYICONDATAW * TrayIconData = (NOTIFYICONDATAW *)StructureBuffer;

	TrayIconData->cbSize = GetStructureLength();

	TrayIconData->hWnd = Notify_Window_Handle;
	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	TrayIconData->uFlags = NIF_MESSAGE | NIF_TIP;

	TrayIconData->uCallbackMessage = WM_EASY_TYPE_CALLBACK_MESSAGE;

	const wchar_t * Tip = L"EasyType";
	TrayIconData->szTip[0] = 0;
	wchar_t_append(TrayIconData->szTip, sizeof(TrayIconData->szTip) / sizeof(wchar_t), Tip);

	if (!Shell_NotifyIconW(NIM_ADD, TrayIconData)) {
		error_last();
		error("Tray_Icon_Create() - error in Shell_NotifyIconW(NIM_ADD)");
		return false;
	}

	Created = true;

	return true;
}




proc Tray_Icon_Release() {
	if (!Created) return;

	byte StructureBuffer[StructureBufferLength];
	memset(StructureBuffer, 0, StructureBufferLength);

	NOTIFYICONDATAW * TrayIconData = (NOTIFYICONDATAW *)StructureBuffer;

	TrayIconData->cbSize = GetStructureLength();

	TrayIconData->hWnd = Notify_Window_Handle;
	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	if (!Shell_NotifyIconW(NIM_DELETE, TrayIconData)) {
		error_last();
		error("Tray_Icon_Release() - error in Shell_NotifyIconW(NIM_DELETE)");
	}

	Created = false;
}




static uint8 Icon_Primary_Language_Id = LANG_NEUTRAL;
static uint8 Icon_Sublanguage_Id = SUBLANG_NEUTRAL;




proc Tray_Icon_Update(HKL Keyboard_Layout) {
	uint8 PrimaryLanguageId = (uint8)(uint)Keyboard_Layout;
	uint8 SublanguageId = (uint8)((uint)Keyboard_Layout >> 8);

	if (PrimaryLanguageId == Icon_Primary_Language_Id && SublanguageId == Icon_Sublanguage_Id) {
		return;
	}

	byte StructureBuffer[StructureBufferLength];
	memset(StructureBuffer, 0, StructureBufferLength);

	NOTIFYICONDATAW * TrayIconData = (NOTIFYICONDATAW *)StructureBuffer;

	TrayIconData->cbSize = GetStructureLength();

	TrayIconData->hWnd = Notify_Window_Handle;
	/* TrayIconData->uID = 0; */ /* Уже 0 - установлено memset-ом */

	TrayIconData->uFlags = NIF_ICON;

	TrayIconData->hIcon = Language_Icon_Get(PrimaryLanguageId, SublanguageId);

	if (!Shell_NotifyIconW(NIM_MODIFY, TrayIconData)) {
		error_last();
		error("Tray_Icon_Update() - error in Shell_NotifyIconW(NIM_MODIFY)");
		return;
	}

	Icon_Primary_Language_Id = PrimaryLanguageId;
	Icon_Sublanguage_Id = SublanguageId;
}
