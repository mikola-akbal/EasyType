#pragma once

#include "..\..\common\generic.h"

enum RootRegistryKey {
	ClassesRoot,
	CurrentConfig,
	CurrentUser,
	LocalMachine,
	Users
};

bool registry_read_uint32(RootRegistryKey RootRegistryKey, const wchar_t * SubKey, const wchar_t * ValueName, uint32 * Value);
bool registry_write_uint32(RootRegistryKey RootRegistryKey, const wchar_t * SubKey, const wchar_t * ValueName, const uint32 Value);
