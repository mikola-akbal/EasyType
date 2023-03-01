#pragma once

#include "framework.h"

#include "units\generic.h"




bool Окно_Коммуникации_Создать();

proc Окно_Коммуникации_Закрыть();




extern HWND Описатель_Окна_Коммуникации;




#define WM_EASY_TYPE_CALLBACK_MESSAGE (WM_APP + 12)
