#include "framework.h"

#include "..\..\M.low.level\common\generic.h"
#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\critical.sections\critical.sections.h"

#include "Hooks.h"
#include "TrayIcon.h"

static critical_section_body critical_section;

static HWND LastForegroundWindowHandle = null;

proc UpdateInitialize() {
	critical_section_initialize(&critical_section);
}

proc UpdateRelease() {
	critical_section_release(&critical_section);
}

proc Update() {
	critical_section_enter(&critical_section);

	HANDLE ProcessHandle = null;

	do {
		HWND ForegroundWindowHandle = GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		*/
		if (!ForegroundWindowHandle) {
			break;
		}

		DWORD ProcessId = 0;
		DWORD ThreadId = GetWindowThreadProcessId(ForegroundWindowHandle, &ProcessId);

		/* Случаи ошибок в документации не указаны */
		HKL KeyboardLayout = GetKeyboardLayout(ThreadId);

		TrayIconUpdate(KeyboardLayout);

		/* Если окно переднего плана то же, что и перед этим,
		 * то нет смысла открывать процесс и выяснять его разрядность -
		 * битность хуков та же
		*/
		if (ForegroundWindowHandle == LastForegroundWindowHandle) {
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
		BOOL Wow64Process;
		if (!IsWow64Process(ProcessHandle, &Wow64Process)) {
			error_last();
			error("Update() - error in IsWow64Process()");
			break;
		}

		if (Wow64Process) {
			HooksSetBitness(32);
		}
		else {
			HooksSetBitness(64);
		}

		LastForegroundWindowHandle = ForegroundWindowHandle;
	} while (0);

	if (ProcessHandle) {
		if (!CloseHandle(ProcessHandle)) {
			error_last();
			error("Update() - error in CloseHandle(ProcessHandle)");
		}
	}

	critical_section_leave(&critical_section);
}
