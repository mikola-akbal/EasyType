#include "framework.h"
#include "EasyType.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\window.functions.h"




namespace Диалог_О_Программе
{
	static HWND Описатель = null;




	static const wchar_t * Заголовок = L"О программе EasyType";




	static const wchar_t * Текст_О_Программе =
L"\
EasyType, Версия 4.0\r\n\
Mikola Akbal̆ © 2023\r\n\r\n\
";




	static
	INT_PTR
	__stdcall
	Оконная_Процедура_Диалога(HWND hDlg, UINT Message, WPARAM wParam, LPARAM lParam)
	{
		UNREFERENCED_PARAMETER(lParam);

		switch (Message)
		{
			case WM_INITDIALOG:
			{
				Диалог_О_Программе::Описатель = hDlg;

				SendMessageW(Диалог_О_Программе::Описатель, WM_SETICON, ICON_BIG, (LPARAM)EasyType::Иконка_Приложения);

				SendMessageW(Диалог_О_Программе::Описатель, WM_SETICON, ICON_SMALL, (LPARAM)EasyType::Иконка_Приложения);

				window_set_standard_font(Диалог_О_Программе::Описатель);

				window_set_text(Диалог_О_Программе::Описатель, Заголовок);

				dialog_item_set_text(Диалог_О_Программе::Описатель, IDC_ABOUT_TEXT, Текст_О_Программе);

				return (INT_PTR)TRUE;
			}




			case WM_COMMAND:
			{
				WORD Command = LOWORD(wParam);

				if (Command == IDOK || Command == IDCANCEL)
				{
					EndDialog(Диалог_О_Программе::Описатель, Command);

					Диалог_О_Программе::Описатель = null;

					return (INT_PTR)TRUE;
				}

				break;
			}
		}




		return (INT_PTR)FALSE;
	}




	proc Показать()
	{
		if (Диалог_О_Программе::Описатель)
		{
			if (!SetForegroundWindow(Диалог_О_Программе::Описатель))
			{
				error_last();

				error(L"Диалог_О_Программе::Показать() - error in SetForegroundWindow()");
			}
		}
		else
		{
			HWND описатель_диалога = CreateDialogParamW
			(
				EasyType::Описатель_Экземпляра,
				MAKEINTRESOURCE(IDD_ABOUT),
				null,
				Оконная_Процедура_Диалога,
				0
			);

			if (описатель_диалога == null)
			{
				error_last();

				error(L"Диалог_О_Программе::Показать() - error in CreateDialogParamW()");

				return;
			}




			ShowWindow(описатель_диалога, SW_SHOWNORMAL);
		}
	}
}
