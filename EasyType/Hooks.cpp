#include "framework.h"

#include "units\generic.h"
#include "units\execute.h"
#include "units\errors.h"
#include "units\threads.h"
#include "units\memory.h"
#include "units\time.h"

#include "..\Communication\Communication.h"

static bool Started = false;




bool Hooks_Run() {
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




static bool Send_Message_To_Control_Window(const wchar_t * WindowClassName, UINT Message) {
	HWND ControlWindow = FindWindowW(WindowClassName, null);
	if (!ControlWindow) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как Hook.Controller.32/64.exe успевают создать контрольные окна
		 *
		 * Создаём поток, который доставит сообщение, как только окно будет создано
		*/

		DelayedMessage * delayedMessage = (DelayedMessage *)memory_allocate(sizeof(DelayedMessage));
		if (!delayedMessage) {
			error("Send_Message_To_Control_Window() - error in memory_allocate()");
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




proc Hooks_Stop() {
	if (!Started) return;

	if (!Send_Message_To_Control_Window(Hook_Controller_64_Window_Class_Name, WM_CLOSE)) {
		error("Hooks_Stop() - error in Send_Message_To_Control_Window(Hook_Controller_64_Window_Class_Name, WM_CLOSE)");
	}

	if (!Send_Message_To_Control_Window(Hook_Controller_32_Window_Class_Name, WM_CLOSE)) {
		error("Hooks_Stop() - error in Send_Message_To_Control_Window(Hook_Controller_32_Window_Class_Name, WM_CLOSE)");
	}

	Started = false;
}




static uint8 Current_Bitness = 0;




proc Hooks_Set_Bitness(uint8 Bitness) {
	if (Bitness != Current_Bitness) {
		if (Bitness == 64) {
			if (!Send_Message_To_Control_Window(Hook_Controller_32_Window_Class_Name, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_32_Window_Class_Name, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Send_Message_To_Control_Window(Hook_Controller_64_Window_Class_Name, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_64_Window_Class_Name, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!Send_Message_To_Control_Window(Hook_Controller_64_Window_Class_Name, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_64_Window_Class_Name, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Send_Message_To_Control_Window(Hook_Controller_32_Window_Class_Name, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_32_Window_Class_Name, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		Current_Bitness = Bitness;
	}
}
