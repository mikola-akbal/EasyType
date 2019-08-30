#include "framework.h"
#include "EasyType.h"

#include "..\common\generic.h"
#include "..\units\errors\errors.h"
#include "..\units\window.functions\window.functions.h"

static HWND DialogHandle = null;

static proc Initialize() {
	window_set_standard_font(DialogHandle);

	HWND ComboBoxVirtualKeys = GetDlgItem(DialogHandle, IDCB_VIRTUAL_KEYS);
	if (!ComboBoxVirtualKeys) {
		error_last();
		error("SettingsDialog.Initialize() - error in GetDlgItem(IDCB_VIRTUAL_KEYS)");
		return;
	}

	combo_box_add(ComboBoxVirtualKeys, L"Pause", VK_PAUSE);
	combo_box_add(ComboBoxVirtualKeys, L"Scroll Lock", VK_SCROLL);
	combo_box_add(ComboBoxVirtualKeys, L"F1", VK_F1);
	combo_box_add(ComboBoxVirtualKeys, L"F2", VK_F2);
	combo_box_add(ComboBoxVirtualKeys, L"F3", VK_F3);
	combo_box_add(ComboBoxVirtualKeys, L"F4", VK_F4);
	combo_box_add(ComboBoxVirtualKeys, L"F5", VK_F5);
	combo_box_add(ComboBoxVirtualKeys, L"F6", VK_F6);
	combo_box_add(ComboBoxVirtualKeys, L"F7", VK_F7);
	combo_box_add(ComboBoxVirtualKeys, L"F8", VK_F8);
	combo_box_add(ComboBoxVirtualKeys, L"F9", VK_F9);
	combo_box_add(ComboBoxVirtualKeys, L"F10", VK_F10);
	combo_box_add(ComboBoxVirtualKeys, L"F11", VK_F11);
	combo_box_add(ComboBoxVirtualKeys, L"F12", VK_F12);

	combo_box_set_current_value(ComboBoxVirtualKeys, VK_PAUSE);
}

static INT_PTR __stdcall DialogProcedure(HWND hDlg, UINT Message, WPARAM wParam, LPARAM lParam) {
	UNREFERENCED_PARAMETER(lParam);

	switch (Message)
	{
		case WM_INITDIALOG:
		{
			DialogHandle = hDlg;
			Initialize();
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

proc SettingsDialogShow() {
	if (DialogHandle) {
		if (!SetForegroundWindow(DialogHandle)) {
			error_last();
			error("SettingsDialogShow() - error in SetForegroundWindow()");
		}
	}
	else {
		HWND dialog_handle = CreateDialogParamW(
			InstanceHandle,
			MAKEINTRESOURCE(IDD_SETTINGS),
			null,
			DialogProcedure,
			0
		);

		if (!dialog_handle) {
			error_last();
			error("SettingsDialogShow() - error in CreateDialogParamW()");
			return;
		}

		ShowWindow(dialog_handle, SW_SHOWNORMAL);
	}
}
