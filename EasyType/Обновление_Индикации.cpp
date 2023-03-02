#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\critical.sections.h"

#include "Контроллеры_Перехватчиков.h"
#include "Иконка_В_Трее.h"




static critical_section_body Критическая_Секция;

static HWND Последний_Описатель_Окна_Переднего_Плана = null;




proc Обновление_Индикации_Инициализировать() {
	critical_section_initialize(&Критическая_Секция);
}




proc Обновление_Индикации_Освободить() {
	critical_section_release(&Критическая_Секция);
}




proc Обновить_Индикацию() {
	critical_section_lock(&Критическая_Секция);

	HANDLE Описатель_Процесса = null;

	do {
		HWND Описатель_Окна_Переднего_Плана = GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		*/
		if (!Описатель_Окна_Переднего_Плана)
		{
			break;
		}




		DWORD Id_Процесса = 0;

		DWORD Id_Потока = GetWindowThreadProcessId(Описатель_Окна_Переднего_Плана, &Id_Процесса);

		/* Случаи ошибок в документации не указаны */
		HKL Раскладка_Клавиатуры = GetKeyboardLayout(Id_Потока);

		Иконка_В_Трее::Установить(Раскладка_Клавиатуры);

		/* Если окно переднего плана то же, что и перед этим,
		 * то нет смысла открывать процесс и выяснять его разрядность -
		 * битность хуков та же
		*/
		if (Описатель_Окна_Переднего_Плана == Последний_Описатель_Окна_Переднего_Плана)
		{
			break;
		}

		if (Id_Процесса == 0)
		{
			error_last();

			error(L"Обновить_Индикацию() - GetWindowThreadProcessId() возвратил Id_Процесса == 0");

			break;
		}




		Описатель_Процесса = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, Id_Процесса);

		if (!Описатель_Процесса) {
			/* Иногда возникает эта ошибка
			 * Видимо, доступ к каким-то системным процессам
			 * Не записываем
			*/
			if (GetLastError() == ERROR_ACCESS_DENIED) {
				break;
			}




			error_last();

			error("Обновить_Индикацию() - error in OpenProcess()");

			break;
		}




		/* Wow64 - Это 32-битный процесс, запущенный на 64-битной платформе
		*/
		BOOL Wow_64_Process;

		if (!IsWow64Process(Описатель_Процесса, &Wow_64_Process)) {
			error_last();

			error("Обновить_Индикацию() - error in IsWow64Process()");

			break;
		}




		if (Wow_64_Process) {
			Контроллеры_Перехватчиков::Установить_Битность(32);
		}
		else {
			Контроллеры_Перехватчиков::Установить_Битность(64);
		}




		Последний_Описатель_Окна_Переднего_Плана = Описатель_Окна_Переднего_Плана;
	} while (false);




	if (Описатель_Процесса) {
		if (!CloseHandle(Описатель_Процесса)) {
			error_last();

			error("Обновить_Индикацию() - error in CloseHandle(Описатель_Процесса)");
		}
	}




	critical_section_unlock(&Критическая_Секция);
}
