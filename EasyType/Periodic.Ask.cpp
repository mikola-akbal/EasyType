#include "units\threads.h"
#include "units\errors.h"
#include "units\events.2.h"

#include "Update.h"

static event_handle EventHandle = null;
static thread_handle ThreadHandle = null;
static bool Exit = false;




static uint32 Thread_Procedure(generic * argument) {
	while (true) {
		if (Exit) {
			return 0;
		}

		Update();

		if (!event_wait(EventHandle, 250)) {
			error("PeriodicAsk.Thread_Procedure() - error in event_wait()");
			thread_sleep(50);
		}
	}
}




bool Periodic_Ask_Run() {
	if (!EventHandle) {
		EventHandle = event_create();
		if (!EventHandle) {
			return false;
		}
	}

	if (!ThreadHandle) {
		ThreadHandle = thread_create(Thread_Procedure);
		if (!ThreadHandle) {
			return false;
		}
	}

	Exit = false;

	return true;
}




proc Periodic_Ask_Stop() {
	Exit = true;

	if (EventHandle) {
		if (!event_set(EventHandle)) {
			error("Periodic_Ask_Stop() - error in event_set()");
		}
	}

	if (ThreadHandle) {
		if (!thread_wait(ThreadHandle)) {
			error("Periodic_Ask_Stop() - error in thread_wait()");
		}
	}

	if (ThreadHandle) {
		if (!thread_release(ThreadHandle)) {
			error("Periodic_Ask_Stop() - error in thread_release()");
		}

		ThreadHandle = null;
	}

	if (EventHandle) {
		if (!event_release(EventHandle)) {
			error("Periodic_Ask_Stop() - error in event_release()");
		}

		EventHandle = null;
	}
}
