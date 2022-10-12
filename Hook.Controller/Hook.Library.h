#pragma once

#include "units\generic.h"

bool Hook_Library_Load();
proc Hook_Library_Release();

extern HMODULE Hook_Library_Handle;

extern HOOKPROC Keyboard_Procedure;
extern HOOKPROC Window_Procedure_Return;
