namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"
#include "Units\Журнал.h"
#include "Units\Окно.h"




#include "EasyType.exe.h"




namespace
Диалог_О_Программе
{
	static
	Framework::HWND
	Описатель = null;




	static
	readonly
	uni_16_le *
	Заголовок = L"О программе EasyType";




	static
	readonly
	uni_16_le *
	Текст_О_Программе =
L"\
EasyType, Версия 4.0\r\n\
Mikola Akbal̆ © 2023\r\n\
";




	static
	Framework::INT_PTR
	__stdcall
	Оконная_Процедура_Диалога(Framework::HWND hDlg, Framework::UINT Message, Framework::WPARAM wParam, Framework::LPARAM lParam)
	{
		UNREFERENCED_PARAMETER(lParam);




		branch (Message)
		{
			equal WM_INITDIALOG:
			{
				Диалог_О_Программе::Описатель = hDlg;




				Framework::SendMessageW(Диалог_О_Программе::Описатель, WM_SETICON, ICON_BIG, (Framework::LPARAM)EasyType_Exe::Иконка_Приложения);

				Framework::SendMessageW(Диалог_О_Программе::Описатель, WM_SETICON, ICON_SMALL, (Framework::LPARAM)EasyType_Exe::Иконка_Приложения);

				Окно::Установить_Стандартный_Шрифт(Диалог_О_Программе::Описатель);

				Окно::Установить_Текст(Диалог_О_Программе::Описатель, Заголовок);

				Окно::Установить_Текст_Элемента_Диалога(Диалог_О_Программе::Описатель, IDC_ABOUT_TEXT, Текст_О_Программе);

				return (Framework::INT_PTR)TRUE;
			}




			equal WM_COMMAND:
			{
				Framework::WORD Команда = (uint16)wParam;

				if (Команда == IDOK ||
					Команда == IDCANCEL)
				{
					Framework::BOOL Результат = Framework::EndDialog(Диалог_О_Программе::Описатель, Команда);

					if (!Результат)
					{
						Исключение Исключение;

						Исключение.Сообщение = L"Ошибка в EndDialog()";

						Исключение.GetLastError = Framework::GetLastError();

						Исключение.Параметры_Указатели[0] = Диалог_О_Программе::Описатель;

						Исключение.Параметры_Uint64[0] = Команда;

						Исключение.Файл = __FILEW__;

						Исключение.Номер_Строки = __LINE__;

						throw Исключение;
					}




					Диалог_О_Программе::Описатель = null;




					return (Framework::INT_PTR)TRUE;
				}

				break;
			}
		}




		return (Framework::INT_PTR)FALSE;
	}




	proc
	Показать()
	{
		if (Диалог_О_Программе::Описатель != null)
		{
			Framework::BOOL Результат = Framework::SetForegroundWindow(Диалог_О_Программе::Описатель);

			if (!Результат)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SetForegroundWindow()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = Диалог_О_Программе::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}
		else
		{
			Framework::HWND Описатель_Диалога = Framework::CreateDialogParamW
			(
				EasyType_Exe::Описатель_Экземпляра,
				(readonly uni_16_le *)IDD_ABOUT,
				null,
				Оконная_Процедура_Диалога,
				0
			);

			if (Описатель_Диалога == null)
			{
				Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в CreateDialogParamW()";

				Исключение.GetLastError = Framework::GetLastError();

				Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

				Исключение.Параметры_Указатели[1] = Оконная_Процедура_Диалога;

				Исключение.Параметры_Uint64[0] = IDD_ABOUT;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Значение, возвращаемое ShowWindow():
			// 
			// If the window was previously visible, the return value is nonzero.
			// If the window was previously hidden, the return value is zero.
			// 
			// Возвращаемое значение не сообщает об ошибке.

			Framework::ShowWindow(Описатель_Диалога, SW_SHOWNORMAL);
		}
	}
}
