#pragma once

// То же, что и mutexes

#include "generic.h"

/*	Wrapping of Windows critical sections.
	Critical sections can be used only by the threads of single process.

	****************************************************************************
	WinBase.h: typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;
	****************************************************************************
	WinNT.h:

	typedef struct _RTL_CRITICAL_SECTION {
		PRTL_CRITICAL_SECTION_DEBUG DebugInfo;

		//
		//  The following three fields control entering and exiting the critical
		//  section for the resource
		//

		LONG LockCount;
		LONG RecursionCount;
		HANDLE OwningThread;        // from the thread's ClientId->UniqueThread
		HANDLE LockSemaphore;
		ULONG_PTR SpinCount;        // force size on 64-bit systems when packed
	} RTL_CRITICAL_SECTION, *PRTL_CRITICAL_SECTION;
	****************************************************************************

	Length of this structure depends on target platform - because of pointers.
*/

#if defined(_WIN64)
	typedef struct {
		byte filler[40];
	} critical_section_body;
#else
	typedef struct {
		byte filler[24];
	} critical_section_body;
#endif

/*	The spin count is useful for critical sections of short duration that can experience high levels of contention.
	Contention for the critical section is constant, and each thread makes an expensive call to the WaitForSingleObject function.
	If the spin count is set properly, the calling thread does not immediately call WaitForSingleObject when contention occurs.
	Instead, the calling thread can acquire ownership of the critical section if it is released during the spin operation.

	You can improve performance significantly by choosing a small spin count for a critical section of short duration.
	The heap manager uses a spin count of roughly 4000 for its per-heap critical sections.
	This gives great performance and scalability in almost all worst-case scenarios.
*/
proc critical_section_initialize(critical_section_body * critical_section, const uint32 spin_count = 4000);

proc critical_section_release(critical_section_body * critical_section);

proc critical_section_lock(critical_section_body * critical_section);
proc critical_section_unlock(critical_section_body * critical_section);
