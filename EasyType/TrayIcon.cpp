#include "framework.h"

#include "EasyType.h"
#include "NotifyWindow.h"
#include "TrayIcon.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"

static GUID Guid = { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
static bool Created = false;

static struct {
	HKL EnglishUS = null;
	HICON EnglishUSIcon = null;

	HKL RussianRU = null;
	HICON RussianRUIcon = null;

	HKL UkrainianUA = null;
	HICON UkrainianUAIcon = null;

	HICON UnknownIcon = null;
} KeyboardLayouts;

static HKL IconKeyboardLayout = null;

bool TrayIconInitialize() {
	KeyboardLayouts.EnglishUS = LoadKeyboardLayoutW(L"00000409", 0);

	KeyboardLayouts.EnglishUSIcon = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCE(IDI_US));
	if (!KeyboardLayouts.EnglishUSIcon) {
		error_last();
		error("TrayIconCreate() - error in LoadIconW(IDI_US)");
		return false;
	}

	KeyboardLayouts.RussianRU = LoadKeyboardLayoutW(L"00000419", 0);

	KeyboardLayouts.RussianRUIcon = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCE(IDI_RUSSIA));
	if (!KeyboardLayouts.RussianRUIcon) {
		error_last();
		error("TrayIconCreate() - error in LoadIconW(IDI_RUSSIA)");
		return false;
	}

	KeyboardLayouts.UkrainianUA = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */

	KeyboardLayouts.UkrainianUAIcon = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCE(IDI_UKRAINE));
	if (!KeyboardLayouts.UkrainianUAIcon) {
		error_last();
		error("TrayIconCreate() - error in LoadIconW(IDI_UKRAINE)");
		return false;
	}

	KeyboardLayouts.UnknownIcon = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCE(IDI_UNKNOWN));
	if (!KeyboardLayouts.UnknownIcon) {
		error_last();
		error("TrayIconCreate() - error in LoadIconW(IDI_UNKNOWN)");
		return false;
	}

	return true;
}

bool TrayIconCreate() {
	if (Created) return true;

	IconKeyboardLayout = null;

	if (CoCreateGuid(&Guid) != S_OK) {
		error_last();
		error("TrayIconCreate() - error in CoCreateGuid()");
		return false;
	}

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.hWnd = NotifyWindowHandle;
	TrayIconData.uFlags = NIF_MESSAGE | NIF_GUID | NIF_TIP;

	TrayIconData.uCallbackMessage = WM_EASY_TYPE_CALLBACK_MESSAGE;

	memcpy(&TrayIconData.guidItem, &Guid, sizeof(GUID));

	const wchar_t * Tip = L"EasyType";
	TrayIconData.szTip[0] = 0;
	wchar_t_append(TrayIconData.szTip, sizeof(TrayIconData.szTip) / sizeof(wchar_t), Tip);

	if (!Shell_NotifyIconW(NIM_ADD, &TrayIconData)) {
		error_last();
		error("TrayIconCreate() - error in Shell_NotifyIconW(NIM_ADD)");
		return false;
	}

	Created = true;

	TrayIconUpdate();

	return true;
}

proc TrayIconRelease() {
	if (!Created) return;

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.uFlags = NIF_GUID;
	memcpy(&TrayIconData.guidItem, &Guid, sizeof(GUID));

	if (!Shell_NotifyIconW(NIM_DELETE, &TrayIconData)) {
		error_last();
		error("TrayIconRelease() - error in Shell_NotifyIconW(NIM_DELETE)");
	}

	IconKeyboardLayout = null;
	Created = false;
}

proc TrayIconUpdate() {
	HWND ForegroundWindowHandle = GetForegroundWindow();

	/* The foreground window can be NULL in certain circumstances,
	 * such as when a window is losing activation
	*/
	if (!ForegroundWindowHandle) {
		return;
	}

	DWORD ThreadId = GetWindowThreadProcessId(ForegroundWindowHandle, null);

	/* Случаи ошибок в документации не указаны */
	HKL KeyboardLayout = GetKeyboardLayout(ThreadId);

	if (KeyboardLayout == IconKeyboardLayout) {
		return;
	}

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.uFlags = NIF_GUID | NIF_ICON;
	memcpy(&TrayIconData.guidItem, &Guid, sizeof(GUID));

	if (KeyboardLayout == KeyboardLayouts.EnglishUS) {
		TrayIconData.hIcon = KeyboardLayouts.EnglishUSIcon;
	}
	else if (KeyboardLayout == KeyboardLayouts.RussianRU) {
		TrayIconData.hIcon = KeyboardLayouts.RussianRUIcon;
	}
	else if (KeyboardLayout == KeyboardLayouts.UkrainianUA) {
		TrayIconData.hIcon = KeyboardLayouts.UkrainianUAIcon;
	}
	else {
		TrayIconData.hIcon = KeyboardLayouts.UnknownIcon;
	}

	if (!Shell_NotifyIconW(NIM_MODIFY, &TrayIconData)) {
		error_last();
		error("TrayIconUpdate() - error in Shell_NotifyIconW(NIM_MODIFY)");
		return;
	}

	IconKeyboardLayout = KeyboardLayout;
}
