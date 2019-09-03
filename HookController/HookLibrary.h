#pragma once

#include "..\common\generic.h"

bool HookLibraryLoad();
proc HookLibraryRelease();

extern HMODULE HookLibraryHandle;

extern HOOKPROC KeyboardProcedure;
extern HOOKPROC WindowProcedure;
extern HOOKPROC WindowProcedureReturn;
