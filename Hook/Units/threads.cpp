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
#include ".\threads.h"




proc
thread_sleep(const uint32 millis)
{
	if(millis == infinite){
		error("thread_sleep() - timeout can not be infinite");
		return;
	}

	if(millis == 0) return;

	Framework::Sleep(millis);
}




proc
thread_yield()
{
	Framework::SwitchToThread();
}




thread_handle
thread_create(thread_function function, generic * argument)
{
	thread_handle result = Framework::CreateThread(null, 0, (Framework::LPTHREAD_START_ROUTINE)function, argument, 0, null);
	if(result) return result;

	error_last();
	error("thread_create() - error in Framework::CreateThread()");
	return null;
}




bool
thread_release(thread_handle thread)
{
	Framework::BOOL result = Framework::CloseHandle(thread);
	if(result) return true;

	error_last();
	error("thread_release() - error in Framework::CloseHandle()");
	return false;
}




/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
	WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
	WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
*/
#define wait_object_0 (0)




bool
thread_wait(thread_handle thread, const uint32 millis, bool * timeout)
{
	Framework::DWORD result = Framework::WaitForSingleObject(thread, millis);

	if(result == wait_object_0){
		if(timeout) *timeout = false;
		return true;
	}

	if(result == WAIT_TIMEOUT){
		if(timeout) *timeout = true;
		return true;
	}

	error_last();
	error("thread_wait() - error in Framework::WaitForSingleObject()");
	return false;
}




bool
thread_set_priority(const thread_priority priority)
{
	Framework::BOOL result = Framework::SetThreadPriority(Framework::GetCurrentThread(), priority);
	if(result) return true;

	error_last();
	error("thread_set_priority() - error in Framework::SetThreadPriority()");
	return false;
}




uint32
thread_get_id(bool executing_of_error)
{
	return Framework::GetCurrentThreadId();
}
