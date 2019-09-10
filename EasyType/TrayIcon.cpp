#include "framework.h"

#include "EasyType.h"
#include "NotifyWindow.h"
#include "TrayIcon.h"

#include "..\units\errors\errors.h"
#include "..\units\strings\strings.h"

static const GUID Guid = { 0x95a6b019, 0xd09b, 0x4537, { 0x88, 0x0b, 0x53, 0xef, 0x2b, 0x55, 0xac, 0x20 } };
static bool Created = false;

static struct {
	HICON US = null;
	HICON Russia = null;
	HICON Ukraine = null;
	HICON Portugal = null;
	HICON Spain = null;
	HICON France = null;
	HICON Italy = null;
	HICON Germany = null;
	HICON Belarus = null;
	HICON Estonia = null;
	HICON Finland = null;
	HICON Hungary = null;
	HICON Latvia = null;
	HICON Lithuania = null;
	HICON Poland = null;
	HICON Romania = null;
	HICON Slovakia = null;
	HICON Sweden = null;
	HICON Unknown = null;
} Icons;

static HICON TakeOrLoadIcon(HICON * IconHandle, uint16 ResourceId) {
	if (*IconHandle) {
		return *IconHandle;
	}

	*IconHandle = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCEW(ResourceId));
	if (*IconHandle == null) {
		error_last();
		error_uint64("TrayIcon.TakeOrLoadIcon() - error in LoadIconW(ResourceId). ResourceId = ", ResourceId);
	}

	return *IconHandle;
}

static HICON GetIcon(uint8 PrimaryLanguageId, uint8 SublanguageId) {
	switch (PrimaryLanguageId) {
		case LANG_ENGLISH:
		{
			return TakeOrLoadIcon(&Icons.US, IDI_US);
		}

		case LANG_RUSSIAN:
		{
			return TakeOrLoadIcon(&Icons.Russia, IDI_RUSSIA);
		}

		case LANG_UKRAINIAN:
		{
			return TakeOrLoadIcon(&Icons.Ukraine, IDI_UKRAINE);
		}

		case LANG_PORTUGUESE:
		{
			return TakeOrLoadIcon(&Icons.Portugal, IDI_PORTUGAL);
		}

		case LANG_SPANISH:
		{
			return TakeOrLoadIcon(&Icons.Spain, IDI_SPAIN);
		}

		case LANG_FRENCH:
		{
			return TakeOrLoadIcon(&Icons.France, IDI_FRANCE);
		}

		case LANG_ITALIAN:
		{
			return TakeOrLoadIcon(&Icons.Italy, IDI_ITALY);
		}

		case LANG_GERMAN:
		{
			return TakeOrLoadIcon(&Icons.Germany, IDI_GERMANY);
		}

		case LANG_BELARUSIAN:
		{
			return TakeOrLoadIcon(&Icons.Belarus, IDI_BELARUS);
		}

		case LANG_ESTONIAN:
		{
			return TakeOrLoadIcon(&Icons.Estonia, IDI_ESTONIA);
		}

		case LANG_FINNISH:
		{
			return TakeOrLoadIcon(&Icons.Finland, IDI_FINLAND);
		}

		case LANG_HUNGARIAN:
		{
			return TakeOrLoadIcon(&Icons.Hungary, IDI_HUNGARY);
		}

		case LANG_LATVIAN:
		{
			return TakeOrLoadIcon(&Icons.Latvia, IDI_LATVIA);
		}

		case LANG_LITHUANIAN:
		{
			return TakeOrLoadIcon(&Icons.Lithuania, IDI_LITHUANIA);
		}

		case LANG_POLISH:
		{
			return TakeOrLoadIcon(&Icons.Poland, IDI_POLAND);
		}

		case LANG_ROMANIAN:
		{
			return TakeOrLoadIcon(&Icons.Romania, IDI_ROMANIA);
		}

		case LANG_SLOVAK:
		{
			return TakeOrLoadIcon(&Icons.Slovakia, IDI_SLOVAKIA);
		}

		case LANG_SWEDISH:
		{
			return TakeOrLoadIcon(&Icons.Sweden, IDI_SWEDEN);
		}
	}

	return TakeOrLoadIcon(&Icons.Unknown, IDI_UNKNOWN);
}

bool TrayIconCreate() {
	if (Created) return true;

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.uFlags = NIF_MESSAGE | NIF_GUID | NIF_TIP | NIF_ICON;

	TrayIconData.hWnd = NotifyWindowHandle;
	TrayIconData.hIcon = ApplicationIcon;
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

	Created = false;
}

static uint8 IconPrimaryLanguageId = LANG_NEUTRAL;
static uint8 IconSublanguageId = SUBLANG_NEUTRAL;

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

	uint8 PrimaryLanguageId = (uint8)(uint)KeyboardLayout;
	uint8 SublanguageId = (uint8)((uint)KeyboardLayout >> 8);

	if (PrimaryLanguageId == IconPrimaryLanguageId && SublanguageId == IconSublanguageId) {
		return;
	}

	NOTIFYICONDATAW TrayIconData;
	memset(&TrayIconData, 0, sizeof(NOTIFYICONDATAW));

	TrayIconData.cbSize = sizeof(NOTIFYICONDATAW);
	TrayIconData.uFlags = NIF_GUID | NIF_ICON;
	memcpy(&TrayIconData.guidItem, &Guid, sizeof(GUID));

	TrayIconData.hIcon = GetIcon(PrimaryLanguageId, SublanguageId);

	if (!Shell_NotifyIconW(NIM_MODIFY, &TrayIconData)) {
		error_last();
		error("TrayIconUpdate() - error in Shell_NotifyIconW(NIM_MODIFY)");
		return;
	}

	IconPrimaryLanguageId = PrimaryLanguageId;
	IconSublanguageId = SublanguageId;
}
