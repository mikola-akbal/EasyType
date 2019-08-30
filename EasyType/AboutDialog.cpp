#include "framework.h"
#include "EasyType.h"

#include "..\common\generic.h"
#include "..\units\errors\errors.h"

static HWND DialogHandle = null;

static INT_PTR __stdcall DialogProcedure(HWND hDlg, UINT Message, WPARAM wParam, LPARAM lParam) {
	UNREFERENCED_PARAMETER(lParam);

	switch (Message)
	{
		case WM_INITDIALOG:
		{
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
		DialogHandle = CreateDialogParamW(
			InstanceHandle,
			MAKEINTRESOURCE(IDD_ABOUT),
			null,
			DialogProcedure,
			0
		);

		if (!DialogHandle) {
			error_last();
			error("AboutDialogShow() - error in CreateDialogParamW()");
			return;
		}

		ShowWindow(DialogHandle, SW_SHOW);
	}
}
