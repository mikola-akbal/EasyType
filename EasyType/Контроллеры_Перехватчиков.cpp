#include "framework.h"

#include "units\generic.h"
#include "units\execute.h"
#include "units\errors.h"
#include "units\threads.h"
#include "units\memory.h"
#include "units\time.h"

#include "..\Коммуникация\Коммуникация.h"




static bool Запущены = false;




bool Контроллеры_Перехватчиков_Запустить() {
	if (Запущены) return true;

	bool Результат = true;

	if (!execute(L"Hook.Controller.64.exe")) { Результат = false; }

	if (!execute(L"Hook.Controller.32.exe")) { Результат = false; }

	Запущены = true;

	return Результат;
}




typedef struct {
	const wchar_t * Имя_Оконного_Класса;

	UINT Сообщение;
} Отложенное_Сообщение;




static uint32 Deliver_Control_Message(generic * argument) {
	Отложенное_Сообщение * delayed_Message = (Отложенное_Сообщение *)argument;

	do {
		uint64 Начало;
		if (!milliseconds_since_unix_epoch(&Начало)) {
			error("Deliver_Control_Message() - error in milliseconds_since_unix_epoch(Начало)");

			break;
		}

		while(true) {
			uint64 Сейчас;
			if (!milliseconds_since_unix_epoch(&Сейчас)) {
				error("Deliver_Control_Message() - error in milliseconds_since_unix_epoch(Сейчас)");

				break;
			}

			uint64 Прошло = Сейчас - Начало;

			if (Прошло > 5 * 1000) {
				error(L"Deliver_Control_Message() - окно с классом \"", delayed_Message->Имя_Оконного_Класса, L"\" так и не появилось");

				break;
			}

			HWND Control_Window = FindWindowW(delayed_Message->Имя_Оконного_Класса, null);
			if (!Control_Window) {
				thread_sleep(50);

				continue;
			}

			SendMessageW(Control_Window, delayed_Message->Сообщение, 0, 0);
			break;
		}
	} while (0);

	memory_free(delayed_Message);

	return 0;
}




static bool Отправить_Сообщение_Контроллеру_Перехватчика(const wchar_t * Имя_Оконного_Класса, UINT Сообщение) {
	HWND Окно_Коммуникации = FindWindowW(Имя_Оконного_Класса, null);

	if (!Окно_Коммуникации) {
		/* При запуске вызов этой функции происходит ДО ТОГО,
		 * как Hook.Controller.32/64.exe успевают создать окна коммуникации
		 *
		 * Создаём поток, который доставит сообщение, как только окно будет создано
		*/

		Отложенное_Сообщение * отложенное_сообщение = (Отложенное_Сообщение *)memory_allocate(sizeof(Отложенное_Сообщение));

		if (!отложенное_сообщение) {
			error("Отправить_Сообщение_Контроллеру_Перехватчика() - error in memory_allocate()");

			return false;
		}

		отложенное_сообщение->Имя_Оконного_Класса = Имя_Оконного_Класса;

		отложенное_сообщение->Сообщение = Сообщение;

		if (!thread_create(Deliver_Control_Message, отложенное_сообщение)) {
			memory_free(отложенное_сообщение);

			return false;
		}

		return true;
	}

	SendMessageW(Окно_Коммуникации, Сообщение, 0, 0);

	return true;
}




proc Контроллеры_Перехватчиков_Остановить() {
	if (!Запущены) return;

	if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_64_Имя_Оконного_Класса, WM_CLOSE)) {
		error("Контроллеры_Перехватчиков_Остановить() - error in Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_64_Имя_Оконного_Класса, WM_CLOSE)");
	}

	if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_32_Имя_Оконного_Класса, WM_CLOSE)) {
		error("Контроллеры_Перехватчиков_Остановить() - error in Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_32_Имя_Оконного_Класса, WM_CLOSE)");
	}

	Запущены = false;
}




static uint8 Текущая_Битность = 0;




proc Контроллеры_Перехватчиков_Установить_Битность(uint8 Битность) {
	if (Битность != Текущая_Битность) {
		if (Битность == 64) {
			if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_32_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"Контроллеры_Перехватчиков_Установить_Битность() - error in Отправить_Сообщение_Контроллеру_Перехватчика(", Контроллер_Перехватчика_32_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_64_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"Контроллеры_Перехватчиков_Установить_Битность() - error in Отправить_Сообщение_Контроллеру_Перехватчика(", Контроллер_Перехватчика_64_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}
		else { /* 32 bit */
			if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_64_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_UNHOOK)) {
				error(L"Контроллеры_Перехватчиков_Установить_Битность() - error in Отправить_Сообщение_Контроллеру_Перехватчика(", Контроллер_Перехватчика_64_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_UNHOOK)");
			}

			if (!Отправить_Сообщение_Контроллеру_Перехватчика(Контроллер_Перехватчика_32_Имя_Оконного_Класса, WM_HOOK_CONTROLLER_HOOK)) {
				error(L"Контроллеры_Перехватчиков_Установить_Битность() - error in Отправить_Сообщение_Контроллеру_Перехватчика(", Контроллер_Перехватчика_32_Имя_Оконного_Класса, L", WM_HOOK_CONTROLLER_HOOK)");
			}
		}

		Текущая_Битность = Битность;
	}
}
