#include "..\..\M.low.level\units\threads\threads.h"
#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\events\events.h"

#include "Update.h"

static event_handle EventHandle = null;
static thread_handle ThreadHandle = null;
static bool Exit = false;

static uint32 ThreadProcedure(generic * argument) {
	while (true) {
		if (Exit) {
			return 0;
		}

		Update();

		if (!event_wait(EventHandle, 250)) {
			error("PeriodicAsk.ThreadProcedure() - error in event_wait()");
			thread_sleep(50);
		}
	}
}

bool PeriodicAskRun() {
	if (!EventHandle) {
		EventHandle = event_create();
		if (!EventHandle) {
			return false;
		}
	}

	if (!ThreadHandle) {
		ThreadHandle = thread_create(ThreadProcedure);
		if (!ThreadHandle) {
			return false;
		}
	}

	Exit = false;

	return true;
}

proc PeriodicAskStop() {
	Exit = true;

	if (EventHandle) {
		if (!event_set(EventHandle)) {
			error("PeriodicAskStop() - error in event_set()");
		}
	}

	if (ThreadHandle) {
		if (!thread_wait(ThreadHandle)) {
			error("PeriodicAskStop() - error in thread_wait()");
		}
	}

	if (ThreadHandle) {
		if (!thread_release(ThreadHandle)) {
			error("PeriodicAskStop() - error in thread_release()");
		}

		ThreadHandle = null;
	}

	if (EventHandle) {
		if (!event_release(EventHandle)) {
			error("PeriodicAskStop() - error in event_release()");
		}

		EventHandle = null;
	}
}
