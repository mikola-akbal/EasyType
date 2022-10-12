#pragma once

#include "framework.h"

#include "units\generic.h"

bool Notify_Window_Create();
proc Notify_Window_Release();

extern HWND Notify_Window_Handle;

#define WM_EASY_TYPE_CALLBACK_MESSAGE (WM_APP + 12)
