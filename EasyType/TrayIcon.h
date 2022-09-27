#pragma once

#include "..\..\M.low.level\common\generic.h"

bool TrayIconCreate();
proc TrayIconRelease();

proc TrayIconUpdate(HKL KeyboardLayout);
