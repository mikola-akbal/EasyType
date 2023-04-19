namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\errors.h"
#include ".\memory.h"
#include ".\events.h"




event_handle
event_create()
{
	Framework::HANDLE result = Framework::CreateEventW(
		null,	/* Default security attributes */
		TRUE,	/* Manual reset */
		FALSE,	/* Initial state - non-signaled */
		null	/* Without name */
	);

	if(result) return result;

	error_last();
	error("event_create() - error in Framework::CreateEventW()");
	return null;
}




bool
event_close(event_handle event)
{
	if(!event) return true;




	Framework::BOOL result = Framework::CloseHandle(event);

	if (result)
	{
		return true;
	}




	error_last();

	error("event_close() - error in Framework::CloseHandle()");

	return false;
}




bool
event_set(event_handle event)
{
	Framework::BOOL result = Framework::SetEvent(event);
	if(result) return true;

	error_last();
	error("event_set() - error in Framework::SetEvent()");
	return false;
}




bool
event_unset(event_handle event)
{
	Framework::BOOL result = Framework::ResetEvent(event);
	if(result) return true;

	error_last();
	error("event_unset() - error in Framework::ResetEvent()");
	return false;
}




bool
event_pulse(event_handle event)
{
	if(!event_set(event)){
		error("event_pulse() - error in event_set(event)");
		return false;
	}

	if(!event_unset(event)){
		error("event_pulse() - error in event_unset(event)");
		return false;
	}

	return true;
}




/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
	WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
	WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
*/
#define wait_object_0 (0)




bool
event_wait(event_handle event, const uint32 millis, bool * timeout)
{
	Framework::DWORD result = Framework::WaitForSingleObject(event, millis);

	if(result == wait_object_0){
		if(timeout) *timeout = false;
		return true;
	}

	if(result == WAIT_TIMEOUT){
		if(timeout) *timeout = true;
		return true;
	}

	error_last();
	error("event_wait() - error in Framework::WaitForSingleObject()");
	return false;
}
