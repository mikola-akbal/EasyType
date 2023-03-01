#include "framework.h"

#include "Dll_С_Перехватчиками.h"

#include "units\errors.h"




static HHOOK Перехватчик_Клавиатуры = null;

static HHOOK Перехватчик_Возврата_Из_Оконной_Процедуры = null;




bool Перехватчики_Установить() {
	if (!Перехватчик_Клавиатуры) {
		Перехватчик_Клавиатуры = SetWindowsHookExW(WH_KEYBOARD, Keyboard_Procedure, Описатель_Dll_С_Перехватчиками, 0);

		if (Перехватчик_Клавиатуры == null) {
			error_last();

			error("Перехватчики_Установить() - error in SetWindowsHookExW(WH_KEYBOARD, Keyboard_Procedure, Описатель_Dll_С_Перехватчиками, 0)");

			return false;
		}
	}

	if (!Перехватчик_Возврата_Из_Оконной_Процедуры) {
		Перехватчик_Возврата_Из_Оконной_Процедуры = SetWindowsHookExW(WH_CALLWNDPROCRET, Window_Procedure_Return, Описатель_Dll_С_Перехватчиками, 0);

		if (Перехватчик_Возврата_Из_Оконной_Процедуры == null) {
			error_last();

			error("Перехватчики_Установить() - error in SetWindowsHookExW(WH_CALLWNDPROCRET, Window_Procedure_Return, Описатель_Dll_С_Перехватчиками, 0)");

			return false;
		}
	}

	return true;
}




proc Перехватчики_Убрать() {
	if (Перехватчик_Клавиатуры) {
		if (!UnhookWindowsHookEx(Перехватчик_Клавиатуры)) {
			error_last();

			error("Перехватчики_Убрать() - error in UnhookWindowsHookEx(Перехватчик_Клавиатуры)");
		}

		Перехватчик_Клавиатуры = null;
	}

	if (Перехватчик_Возврата_Из_Оконной_Процедуры) {
		if (!UnhookWindowsHookEx(Перехватчик_Возврата_Из_Оконной_Процедуры)) {
			error_last();

			error("Перехватчики_Убрать() - error in UnhookWindowsHookEx(Перехватчик_Возврата_Из_Оконной_Процедуры)");
		}

		Перехватчик_Возврата_Из_Оконной_Процедуры = null;
	}
}
