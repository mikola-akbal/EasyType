#pragma once

#include "..\common\generic.h"

extern HMODULE HookLibraryHandle;
extern HOOKPROC KeyboardProcedure;
extern HOOKPROC GetMessageProcedure;

bool HookLibraryLoad();
proc HookLibraryRelease();
