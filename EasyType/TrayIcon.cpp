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

	CoCreateGuid(&TrayIconData.guidItem);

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
		TrayIconData.uFlags = NIF_GUID;

		if (!Shell_NotifyIconW(NIM_DELETE, &TrayIconData)) {
			error_last();
			error("TrayIconRelease() - error in Shell_NotifyIconW(NIM_DELETE)");
		}

		Created = false;
	}
}
