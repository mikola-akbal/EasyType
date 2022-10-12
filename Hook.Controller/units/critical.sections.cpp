// То же, что и mutexes

#include "generic.h"
#include "critical.sections.h"

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
}

proc
critical_section_initialize(critical_section_body * critical_section, const uint32 spin_count){
	Windows::InitializeCriticalSection((Windows::LPCRITICAL_SECTION)critical_section);
	Windows::SetCriticalSectionSpinCount((Windows::LPCRITICAL_SECTION)critical_section, spin_count);
}

proc
critical_section_release(critical_section_body * critical_section){
	Windows::DeleteCriticalSection((Windows::LPCRITICAL_SECTION)critical_section);
}

proc
critical_section_lock(critical_section_body * critical_section){
	Windows::EnterCriticalSection((Windows::LPCRITICAL_SECTION)critical_section);
}

proc
critical_section_unlock(critical_section_body * critical_section){
	Windows::LeaveCriticalSection((Windows::LPCRITICAL_SECTION)critical_section);
}
