#pragma once

#include "..\common\generic.h"

/*	Call this function on startup for replace standard invalid parameter handler of CRT
	(that terminates program) for our non-terminating.
*/
proc crt_initialize();
