#include "framework.h"

#include "units\generic.h"
#include "units\execute.h"
#include "units\errors.h"
#include "units\threads.h"
#include "units\memory.h"
#include "units\time.h"

#include "..\Communication.2\Communication.2.h"

static bool Started = false;

bool HooksRun() {
	if (Started) return true;

	bool Result = true;

	if (!execute(L"Hook.Controller.64.exe")) { Result = false; }
	if (!execute(L"Hook.Controller.32.exe")) { Result = false; }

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
		 * как Hook.Controller.32/64.exe успевают создать контрольные окна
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

	if (!SendMessageToControlWindow(Hook_Controller_64_Window_Class_Name, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(Hook_Controller_64_Window_Class_Name, WM_CLOSE)");
	}

	if (!SendMessageToControlWindow(Hook_Controller_32_Window_Class_Name, WM_CLOSE)) {
		error("HooksStop() - error in SendMessageToControlWindow(Hook_Controller_32_Window_Class_Name, WM_CLOSE)");
	}

	Started = false;
}

static uint8 CurrentBitness = 0;

proc HooksSetBitness(uint8 Bitness) {
	if (Bitness != CurrentBitness) {
		if (Bitness == 64) {
			if (!SendMessageToControlWindow(Hook_Controller_32_Window_Class_Name, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", Hook_Controller_32_Window_Class_Name, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(Hook_Controller_64_Window_Class_Name, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", Hook_Controller_64_Window_Class_Name, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!SendMessageToControlWindow(Hook_Controller_64_Window_Class_Name, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", Hook_Controller_64_Window_Class_Name, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!SendMessageToControlWindow(Hook_Controller_32_Window_Class_Name, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in SendMessageToControlWindow(", Hook_Controller_32_Window_Class_Name, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		CurrentBitness = Bitness;
	}
}
