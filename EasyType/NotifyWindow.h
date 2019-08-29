#pragma once

#include "framework.h"

#include "..\common\generic.h"

bool NotifyWindowCreate();
proc NotifyWindowRelease();

extern HWND NotifyWindowHandle;

#define WM_NOTIFY_WINDOW_CALLBACK_MESSAGE (WM_APP + 12)
