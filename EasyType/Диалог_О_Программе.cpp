#include "framework.h"
#include "EasyType.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\window.functions.h"




static HWND Описатель_Диалога = null;




static INT_PTR __stdcall Оконная_Процедура_Диалога(HWND hDlg, UINT Message, WPARAM wParam, LPARAM lParam) {
	UNREFERENCED_PARAMETER(lParam);

	switch (Message)
	{
		case WM_INITDIALOG:
		{
			Описатель_Диалога = hDlg;

			window_set_standard_font(Описатель_Диалога);

			SendMessageW(Описатель_Диалога, WM_SETICON, ICON_BIG, (LPARAM)Иконка_Приложения);

			SendMessageW(Описатель_Диалога, WM_SETICON, ICON_SMALL, (LPARAM)Иконка_Приложения);

			return (INT_PTR)TRUE;
		}




		case WM_COMMAND:
		{
			WORD Command = LOWORD(wParam);

			if (Command == IDOK || Command == IDCANCEL)
			{
				EndDialog(Описатель_Диалога, Command);

				Описатель_Диалога = null;

				return (INT_PTR)TRUE;
			}

			break;
		}
	}




	return (INT_PTR)FALSE;
}




proc Диалог_О_Программе_Показать() {
	if (Описатель_Диалога) {
		if (!SetForegroundWindow(Описатель_Диалога)) {
			error_last();

			error("Диалог_О_Программе_Показать() - error in SetForegroundWindow()");
		}
	}
	else {
		HWND dialog_handle = CreateDialogParamW(
			Описатель_Экземпляра,
			MAKEINTRESOURCE(IDD_ABOUT),
			null,
			Оконная_Процедура_Диалога,
			0
		);

		if (!dialog_handle) {
			error_last();

			error("Диалог_О_Программе_Показать() - error in CreateDialogParamW()");

			return;
		}




		ShowWindow(dialog_handle, SW_SHOWNORMAL);
	}
}
