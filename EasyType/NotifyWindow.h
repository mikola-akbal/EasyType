#pragma once

#include "framework.h"

#include "units\generic.h"

bool NotifyWindowCreate();
proc NotifyWindowRelease();

extern HWND NotifyWindowHandle;

#define WM_EASY_TYPE_CALLBACK_MESSAGE (WM_APP + 12)
