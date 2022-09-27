#include "framework.h"
#include "EasyType.h"

#include "..\..\M.low.level\common\generic.h"
#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\window.functions\window.functions.h"

static HWND DialogHandle = null;

static INT_PTR __stdcall DialogProcedure(HWND hDlg, UINT Message, WPARAM wParam, LPARAM lParam) {
	UNREFERENCED_PARAMETER(lParam);

	switch (Message)
	{
		case WM_INITDIALOG:
		{
			DialogHandle = hDlg;
			window_set_standard_font(DialogHandle);

			SendMessageW(DialogHandle, WM_SETICON, ICON_BIG, (LPARAM)ApplicationIcon);
			SendMessageW(DialogHandle, WM_SETICON, ICON_SMALL, (LPARAM)ApplicationIcon);

			return (INT_PTR)TRUE;
		}

		case WM_COMMAND:
		{
			WORD Command = LOWORD(wParam);
			if (Command == IDOK || Command == IDCANCEL)
			{
				EndDialog(DialogHandle, Command);
				DialogHandle = null;
				return (INT_PTR)TRUE;
			}

			break;
		}
	}

	return (INT_PTR)FALSE;
}

proc AboutDialogShow() {
	if (DialogHandle) {
		if (!SetForegroundWindow(DialogHandle)) {
			error_last();
			error("AboutDialogShow() - error in SetForegroundWindow()");
		}
	}
	else {
		HWND dialog_handle = CreateDialogParamW(
			InstanceHandle,
			MAKEINTRESOURCE(IDD_ABOUT),
			null,
			DialogProcedure,
			0
		);

		if (!dialog_handle) {
			error_last();
			error("AboutDialogShow() - error in CreateDialogParamW()");
			return;
		}

		ShowWindow(dialog_handle, SW_SHOWNORMAL);
	}
}
