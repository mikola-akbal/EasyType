#include "framework.h"

#include "..\..\M.low.level\common\generic.h"
#include "..\..\M.low.level\units\execute\execute.h"
#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\threads\threads.h"
#include "..\..\M.low.level\units\memory\memory.h"
#include "..\..\M.low.level\units\time\time.h"

#include "..\communication\communication.h"

static bool Started = false;

bool HooksRun() {
	if (Started) return true;

	bool Result = true;

	if (!execute(L"HookController64.exe")) { Result = false; }
	if (!execute(L"HookController32.exe")) { Result = false; }

	Started = true;

	return Result;
}

typedef struct {
	const wchar_t * WindowClassName;
	UINT Message;
} DelayedMessage;

static uint32 DeliverControlMessage(generic * argument) {
	DelayedMessage * delayedMessage = (DelayedMessage *)argument;

	do {
		uint64 TimeBegin;
		if (!milliseconds_since_unix_epoch(&TimeBegin)) {
			error("DeliverControlMessage() - error in milliseconds_since_unix_epoch(TimeBegin)");
			break;
		}

		while(true) {
			uint64 TimeNow;
			if (!milliseconds_since_unix_epoch(&TimeNow)) {
				error("DeliverControlMessage() - error in milliseconds_since_unix_epoch(TimeNow)");
				break;
			}

			uint64 Elapsed = TimeNow - TimeBegin;

			if (Elapsed > 5 * 1000) {
				error(L"DeliverControlMessage() - окно с классом \"", delayedMessage->WindowClassName, L"\" так и не появилось");
				break;
			}

			HWND ControlWindow = FindWindowW(delayedMessage->WindowClassName, null);
			if (!ControlWindow) {
				thread_sleep(50);
				continue;
			}

			SendMessageW(ControlWindow, delayedMessage->Message, 0, 0);
			break;
		}
	} while (0);

	memory_free(delayedMessage);

	return 0;
}

static bool SendMessageToControlWindow(const wchar_t * WindowClassName, UINT Message) {
	HWND ControlWindow = FindWindowW(WindowClassName, null);
	if (!ControlWindow) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как HookController32/64.exe успевают создать контрольные окна
		 *
		 * Создаём поток, который доставит сообщение, как только окно будет создано
		*/

		DelayedMessage * delayedMessage = (DelayedMessage *)memory_allocate(sizeof(DelayedMessage));
		if (!delayedMessage) {
			error("SendMessageToControlWindow() - error in memory_allocate()");
			return false;
		}

		delayedMessage->WindowClassName = WindowClassName;
		delayedMessage->Message = Message;

		if (!thread_create(DeliverControlMessage, delayedMessage)) {
			memory_free(delayedMessage);
			return false;
		}

		return true;
	}

	SendMessageW(ControlWindow, Message, 0, 0);

	return true;
}

proc HooksStop() {
	if (!Started) return;

	if (!SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(HookController64WindowClassName, WM_CLOSE)");
	}

	if (!SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(HookController32WindowClassName, WM_CLOSE)");
	}

	Started = false;
}

static uint8 CurrentBitness = 0;

proc HooksSetBitness(uint8 Bitness) {
	if (Bitness != CurrentBitness) {
		if (Bitness == 64) {
			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController32WindowClassName, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController64WindowClassName, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!SendMessageToControlWindow(HookController64WindowClassName, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController64WindowClassName, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(HookController32WindowClassName, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", HookController32WindowClassName, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		CurrentBitness = Bitness;
	}
}
