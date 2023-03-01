#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\critical.sections.h"

#include "Контроллеры_Перехватчиков.h"
#include "Иконка_В_Трее.h"

static critical_section_body critical_section;

static HWND Last_Foreground_Window_Handle = null;




proc Update_Initialize() {
	critical_section_initialize(&critical_section);
}




proc Update_Release() {
	critical_section_release(&critical_section);
}




proc Update() {
	critical_section_lock(&critical_section);

	HANDLE ProcessHandle = null;

	do {
		HWND Foreground_Window_Handle = GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		*/
		if (!Foreground_Window_Handle) {
			break;
		}

		DWORD ProcessId = 0;
		DWORD ThreadId = GetWindowThreadProcessId(Foreground_Window_Handle, &ProcessId);

		/* Случаи ошибок в документации не указаны */
		HKL Keyboard_Layout = GetKeyboardLayout(ThreadId);

		Обновить_Иконку_В_Трее(Keyboard_Layout);

		/* Если окно переднего плана то же, что и перед этим,
		 * то нет смысла открывать процесс и выяснять его разрядность -
		 * битность хуков та же
		*/
		if (Foreground_Window_Handle == Last_Foreground_Window_Handle) {
			break;
		}

		if (ProcessId == 0) {
			error_last();
			error(L"Update() - GetWindowThreadProcessId() возвратил ProcessId == 0");
			break;
		}

		ProcessHandle = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, ProcessId);
		if (!ProcessHandle) {
			/* Иногда возникает эта ошибка
			 * Видимо, доступ к каким-то системным процессам
			 * Не записываем
			*/
			if (GetLastError() == ERROR_ACCESS_DENIED) {
				break;
			}

			error_last();
			error("Update() - error in OpenProcess()");
			break;
		}

		/* Wow64 - Это 32-битный процесс, запущенный на 64-битной платформе
		*/
		BOOL Wow_64_Process;
		if (!IsWow64Process(ProcessHandle, &Wow_64_Process)) {
			error_last();
			error("Update() - error in IsWow64Process()");
			break;
		}

		if (Wow_64_Process) {
			Контроллеры_Перехватчиков_Установить_Битность(32);
		}
		else {
			Контроллеры_Перехватчиков_Установить_Битность(64);
		}

		Last_Foreground_Window_Handle = Foreground_Window_Handle;
	} while (0);

	if (ProcessHandle) {
		if (!CloseHandle(ProcessHandle)) {
			error_last();
			error("Update() - error in CloseHandle(ProcessHandle)");
		}
	}

	critical_section_unlock(&critical_section);
}
