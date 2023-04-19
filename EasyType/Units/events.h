#pragma once




#include ".\Generic.h"




/* WinNT.h: typedef PVOID HANDLE; */
typedef generic * event_handle;

event_handle event_create();
bool event_close(event_handle event);

bool event_set(event_handle event);
bool event_unset(event_handle event);
bool event_pulse(event_handle event);

#if !defined(infinite)
	/* WinBase.h: #define INFINITE 0xFFFFFFFF */
	#define infinite (0xFFFFFFFF)
#endif

bool event_wait(event_handle event, const uint32 millis = infinite, bool * timeout = null);
