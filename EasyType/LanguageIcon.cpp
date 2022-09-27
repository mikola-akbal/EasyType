#include "framework.h"

#include "EasyType.h"

#include "..\..\M.low.level\units\errors\errors.h"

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

static HICON Take(HICON * IconHandle, uint16 ResourceId) {
	if (*IconHandle) {
		return *IconHandle;
	}

	*IconHandle = LoadIconW((HINSTANCE)InstanceHandle, MAKEINTRESOURCEW(ResourceId));
	if (*IconHandle == null) {
		error_last();
		error_uint64("TrayIcon.Take() - error in LoadIconW(ResourceId). ResourceId = ", ResourceId);
	}

	return *IconHandle;
}

HICON LanguageIconGet(uint8 PrimaryLanguageId, uint8 SublanguageId) {
	switch (PrimaryLanguageId) {
		case LANG_ENGLISH:
		{
			return Take(&Icons.US, IDI_US);
		}

		case LANG_RUSSIAN:
		{
			return Take(&Icons.Russia, IDI_RUSSIA);
		}

		case LANG_UKRAINIAN:
		{
			return Take(&Icons.Ukraine, IDI_UKRAINE);
		}

		case LANG_PORTUGUESE:
		{
			return Take(&Icons.Portugal, IDI_PORTUGAL);
		}

		case LANG_SPANISH:
		{
			return Take(&Icons.Spain, IDI_SPAIN);
		}

		case LANG_FRENCH:
		{
			return Take(&Icons.France, IDI_FRANCE);
		}

		case LANG_ITALIAN:
		{
			return Take(&Icons.Italy, IDI_ITALY);
		}

		case LANG_GERMAN:
		{
			return Take(&Icons.Germany, IDI_GERMANY);
		}

		case LANG_BELARUSIAN:
		{
			return Take(&Icons.Belarus, IDI_BELARUS);
		}

		case LANG_ESTONIAN:
		{
			return Take(&Icons.Estonia, IDI_ESTONIA);
		}

		case LANG_FINNISH:
		{
			return Take(&Icons.Finland, IDI_FINLAND);
		}

		case LANG_HUNGARIAN:
		{
			return Take(&Icons.Hungary, IDI_HUNGARY);
		}

		case LANG_LATVIAN:
		{
			return Take(&Icons.Latvia, IDI_LATVIA);
		}

		case LANG_LITHUANIAN:
		{
			return Take(&Icons.Lithuania, IDI_LITHUANIA);
		}

		case LANG_POLISH:
		{
			return Take(&Icons.Poland, IDI_POLAND);
		}

		case LANG_ROMANIAN:
		{
			return Take(&Icons.Romania, IDI_ROMANIA);
		}

		case LANG_SLOVAK:
		{
			return Take(&Icons.Slovakia, IDI_SLOVAKIA);
		}

		case LANG_SWEDISH:
		{
			return Take(&Icons.Sweden, IDI_SWEDEN);
		}
	}

	return Take(&Icons.Unknown, IDI_UNKNOWN);
}
