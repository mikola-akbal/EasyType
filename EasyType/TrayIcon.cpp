#include "framework.h"

#include "EasyType.h"
#include "NotifyWindow.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"

static GUID Guid = { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
static bool Created = false;

bool TrayIconCreate() {
	if (Created) return true;

	if (CoCreateGuid(&Guid) != S_OK) {
		error_last();
		error("TrayIconCreate() - error in CoCreateGuid()");
		return false;
	}

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.hWnd = NotifyWindowHandle;
	TrayIconData.uFlags = NIF_MESSAGE | NIF_ICON | NIF_GUID | NIF_TIP;

	TrayIconData.uCallbackMessage = WM_NOTIFY_WINDOW_CALLBACK_MESSAGE;
	TrayIconData.hIcon = LoadIcon(InstanceHandle, MAKEINTRESOURCE(IDI_EASYTYPE));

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

	Created = false;
}
