#include "framework.h"

#include "EasyType.h"
#include "NotifyWindow.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"

static NOTIFYICONDATAW TrayIconData;
static bool Created = false;

bool TrayIconCreate() {
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.hWnd = NotifyWindowHandle;
	TrayIconData.uFlags = NIF_MESSAGE | NIF_ICON | NIF_GUID | NIF_TIP;

	TrayIconData.uCallbackMessage = WM_NOTIFY_WINDOW_CALLBACK_MESSAGE;
	TrayIconData.hIcon = LoadIcon(InstanceHandle, MAKEINTRESOURCE(IDI_EASYTYPE));

	TrayIconData.guidItem.Data1 = (uint32)0x094b9e4d;
	TrayIconData.guidItem.Data2 = (uint16)0x4b6f;
	TrayIconData.guidItem.Data3 = (uint16)0x9acf;
	TrayIconData.guidItem.Data4[0] = 0x39;
	TrayIconData.guidItem.Data4[1] = 0x7b;
	TrayIconData.guidItem.Data4[2] = 0x42;
	TrayIconData.guidItem.Data4[3] = 0x21;
	TrayIconData.guidItem.Data4[4] = 0x50;
	TrayIconData.guidItem.Data4[5] = 0x3c;
	TrayIconData.guidItem.Data4[6] = 0xb8;
	TrayIconData.guidItem.Data4[7] = 0xf7;

	const wchar_t * Tip = L"EasyType";
	TrayIconData.szTip[0] = 0;
	wchar_t_append(TrayIconData.szTip, sizeof(TrayIconData.szTip) / sizeof(wchar_t), Tip);

	TrayIconData.dwState = NIS_HIDDEN;
	TrayIconData.dwStateMask = NIS_HIDDEN;

	if (!Shell_NotifyIconW(NIM_ADD, &TrayIconData)) {
		error_last();
		error("TrayIconCreate() - error in Shell_NotifyIconW(NIM_ADD)");
		return false;
	}

	Created = true;

	return true;
}

proc TrayIconRelease() {
	if (Created) {
		if (!Shell_NotifyIconW(NIM_DELETE, &TrayIconData)) {
			error_last();
			error("TrayIconRelease() - error in Shell_NotifyIconW(NIM_DELETE)");
		}

		Created = false;
	}
}
