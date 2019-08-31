#pragma once

#include "..\common\generic.h"

extern HMODULE HookLibraryHandle;
extern HOOKPROC KeyboardProcedure;
extern HOOKPROC WindowProcedure;

bool HookLibraryLoad();
proc HookLibraryRelease();
