#include "framework.h"

#include "units\generic.h"
#include "units\execute.h"
#include "units\errors.h"
#include "units\threads.h"
#include "units\memory.h"
#include "units\time.h"

#include "..\Коммуникация\Коммуникация.h"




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
	const wchar_t * Window_Class_Name;
	UINT Message;
} Delayed_Message;




static uint32 Deliver_Control_Message(generic * argument) {
	Delayed_Message * delayed_Message = (Delayed_Message *)argument;

	do {
		uint64 Time_Begin;
		if (!milliseconds_since_unix_epoch(&Time_Begin)) {
			error("Deliver_Control_Message() - error in milliseconds_since_unix_epoch(Time_Begin)");
			break;
		}

		while(true) {
			uint64 Time_Now;
			if (!milliseconds_since_unix_epoch(&Time_Now)) {
				error("Deliver_Control_Message() - error in milliseconds_since_unix_epoch(Time_Now)");
				break;
			}

			uint64 Elapsed = Time_Now - Time_Begin;

			if (Elapsed > 5 * 1000) {
				error(L"Deliver_Control_Message() - окно с классом \"", delayed_Message->Window_Class_Name, L"\" так и не появилось");
				break;
			}

			HWND Control_Window = FindWindowW(delayed_Message->Window_Class_Name, null);
			if (!Control_Window) {
				thread_sleep(50);
				continue;
			}

			SendMessageW(Control_Window, delayed_Message->Message, 0, 0);
			break;
		}
	} while (0);

	memory_free(delayed_Message);

	return 0;
}




static bool Send_Message_To_Control_Window(const wchar_t * Window_Class_Name, UINT Message) {
	HWND ControlWindow = FindWindowW(Window_Class_Name, null);
	if (!ControlWindow) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как Hook.Controller.32/64.exe успевают создать контрольные окна
		 *
		 * Создаём поток, который доставит сообщение, как только окно будет создано
		*/

		Delayed_Message * delayedMessage = (Delayed_Message *)memory_allocate(sizeof(Delayed_Message));
		if (!delayedMessage) {
			error("Send_Message_To_Control_Window() - error in memory_allocate()");
			return false;
		}

		delayedMessage->Window_Class_Name = Window_Class_Name;
		delayedMessage->Message = Message;

		if (!thread_create(Deliver_Control_Message, delayedMessage)) {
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

	if (!Send_Message_To_Control_Window(Hook_Controller_64_Имя_Оконного_Класса, WM_CLOSE)) {
		error("Hooks_Stop() - error in Send_Message_To_Control_Window(Hook_Controller_64_Имя_Оконного_Класса, WM_CLOSE)");
	}

	if (!Send_Message_To_Control_Window(Hook_Controller_32_Имя_Оконного_Класса, WM_CLOSE)) {
		error("Hooks_Stop() - error in Send_Message_To_Control_Window(Hook_Controller_32_Имя_Оконного_Класса, WM_CLOSE)");
	}

	Started = false;
}




static uint8 Current_Bitness = 0;




proc Hooks_Set_Bitness(uint8 Bitness) {
	if (Bitness != Current_Bitness) {
		if (Bitness == 64) {
			if (!Send_Message_To_Control_Window(Hook_Controller_32_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_32_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Send_Message_To_Control_Window(Hook_Controller_64_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_64_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!Send_Message_To_Control_Window(Hook_Controller_64_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_64_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Send_Message_To_Control_Window(Hook_Controller_32_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"SetBitness() - error in Send_Message_To_Control_Window(", Hook_Controller_32_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		Current_Bitness = Bitness;
	}
}
