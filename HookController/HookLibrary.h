#pragma once

#include "units\generic.h"

bool HookLibraryLoad();
proc HookLibraryRelease();

extern HMODULE HookLibraryHandle;

extern HOOKPROC KeyboardProcedure;
extern HOOKPROC WindowProcedure;
extern HOOKPROC WindowProcedureReturn;
