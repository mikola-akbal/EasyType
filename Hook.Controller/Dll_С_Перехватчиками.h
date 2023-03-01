#pragma once

#include "units\generic.h"




bool Dll_С_Перехватчиками_Загрузить();

proc Dll_С_Перехватчиками_Освободить();




extern HMODULE Описатель_Dll_С_Перехватчиками;




extern HOOKPROC Keyboard_Procedure;

extern HOOKPROC Window_Procedure_Return;
