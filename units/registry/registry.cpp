#include "..\..\common\framework.h"

#include "..\..\common\generic.h"
#include "..\errors\errors.h"
#include "registry.h"

static HKEY TranslateToHKEY(RootRegistryKey RootRegistryKey) {
	switch (RootRegistryKey) {
		case ClassesRoot: { return HKEY_CLASSES_ROOT; }
		case CurrentConfig: { return HKEY_CURRENT_CONFIG; }
		case CurrentUser: { return HKEY_CURRENT_USER; }
		case LocalMachine: { return HKEY_LOCAL_MACHINE; }
		case Users: { return HKEY_USERS; }
	}

	return null;
}

bool registry_read_uint32(RootRegistryKey RootRegistryKey, const wchar_t * SubKey, const wchar_t * ValueName, uint32 * Value)
{
	HKEY RootKey = TranslateToHKEY(RootRegistryKey);

	bool FunctionResult = true;

	HKEY SubKeyHandle = null;

	do {
		LSTATUS Result = RegOpenKeyExW(RootKey, SubKey, 0, KEY_QUERY_VALUE, &SubKeyHandle);
		if (Result != ERROR_SUCCESS) {
			/* Считаем эту ошибку типичной, и "не ошибкой"
			 * Часто запрашиваем значения ключей, которые ещё не сохранены в реестре
			 *
			 * Сообщение об ошибке не записываем
			*/
			if (Result == ERROR_FILE_NOT_FOUND) {
				FunctionResult = false;
				break;
			}

			error_code(Result);
			error("registry_read_uint32() - error in RegOpenKeyExW()");
			FunctionResult = false;
			break;
		}

		DWORD DataType;
		DWORD Data;
		DWORD DataLength = sizeof(DWORD);
		Result = RegQueryValueExW(SubKeyHandle, ValueName, null, &DataType, (byte*)&Data, &DataLength);
		if (Result != ERROR_SUCCESS) {
			/* Считаем эту ошибку типичной, и "не ошибкой"
			 * Часто запрашиваем значения ключей, которые ещё не сохранены в реестре
			 *
			 * Сообщение об ошибке не записываем
			*/
			if (Result == ERROR_FILE_NOT_FOUND) {
				FunctionResult = false;
				break;
			}

			error_code(Result);
			error("registry_read_uint32() - error in RegQueryValueExW()");
			FunctionResult = false;
			break;
		}

		if (DataType != REG_DWORD) {
			error(L"registry_read_uint32() - тип значения не равен REG_DWORD");
			FunctionResult = false;
			break;
		}

		if (DataLength != sizeof(DWORD)) {
			error("registry_read_uint32() - DataLength != sizeof(DWORD)");
			FunctionResult = false;
			break;
		}

		*Value = Data;
	} while (0);

	if (SubKeyHandle) {
		LSTATUS Result = RegCloseKey(SubKeyHandle);
		if (Result != ERROR_SUCCESS) {
			error_code(Result);
			error("registry_read_uint32() - error in RegCloseKey()");
		}
	}

	return FunctionResult;
}

bool registry_write_uint32(RootRegistryKey RootRegistryKey, const wchar_t * SubKey, const wchar_t * ValueName, const uint32 Value)
{
	HKEY RootKey = TranslateToHKEY(RootRegistryKey);

	bool FunctionResult = true;

	HKEY SubKeyHandle = null;

	do {
		LSTATUS Result = RegCreateKeyExW(RootKey, SubKey, 0, null, REG_OPTION_NON_VOLATILE, KEY_CREATE_SUB_KEY | KEY_SET_VALUE, null, &SubKeyHandle, null);
		if (Result != ERROR_SUCCESS) {
			error_code(Result);
			error("registry_write_uint32() - error in RegCreateKeyExW()");
			FunctionResult = false;
			break;
		}

		Result = RegSetValueExW(SubKeyHandle, ValueName, 0, REG_DWORD, (byte *)&Value, sizeof(uint32));
		if (Result != ERROR_SUCCESS) {
			error_code(Result);
			error("registry_write_uint32() - error in RegSetValueExW()");
			FunctionResult = false;
			break;
		}
	} while (0);

	if (SubKeyHandle) {
		LSTATUS Result = RegCloseKey(SubKeyHandle);
		if (Result != ERROR_SUCCESS) {
			error_code(Result);
			error("registry_write_uint32() - error in RegCloseKey()");
		}
	}

	return FunctionResult;
}
