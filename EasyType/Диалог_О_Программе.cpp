namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Generic.h"
#include "Libraries\Журнал.h"
#include "Libraries\Окно.h"




#include "EasyType.h"
#include "Диалог_О_Программе.h"




namespace
Диалог_О_Программе
{
	static
	Фреймворк::HWND
	Описатель =
	null;




	static
	readonly
	uni_16_le *
	Заголовок =
	L"О программе EasyType";




	static
	readonly
	uni_16_le *
	Текст_О_Программе =
L"\
EasyType, Версия 5.0\r\n\
Mikola Akbal̆ © 2026\r\n\
";




	static
	Фреймворк::INT_PTR
	__stdcall
	Оконная_Процедура_Диалога
	(
		Фреймворк::HWND hDlg,
		Фреймворк::UINT Message,
		Фреймворк::WPARAM wParam,
		Фреймворк::LPARAM lParam
	)
	{
		UNREFERENCED_PARAMETER(lParam);




		branch (Message)
		{
			equal
			WM_INITDIALOG:
			{
				Диалог_О_Программе::Описатель =
				hDlg;




				Фреймворк::SendMessageW
				(
					Диалог_О_Программе::Описатель,
					WM_SETICON,
					ICON_BIG,
					(Фреймворк::LPARAM)EasyType::Иконка_Приложения
				);

				Фреймворк::SendMessageW
				(
					Диалог_О_Программе::Описатель,
					WM_SETICON,
					ICON_SMALL,
					(Фреймворк::LPARAM)EasyType::Иконка_Приложения
				);

				Окно::Установить_Стандартный_Шрифт(Диалог_О_Программе::Описатель);

				Окно::Установить_Текст(Диалог_О_Программе::Описатель, Заголовок);

				Окно::Установить_Текст_Элемента_Диалога
				(
					Диалог_О_Программе::Описатель,
					IDC_ABOUT_TEXT,
					Текст_О_Программе
				);




				return
				(Фреймворк::INT_PTR)
				TRUE;
			}




			equal
			WM_COMMAND:
			{
				readonly
				Фреймворк::WORD
				Команда =
				(uint16)
				wParam;

				if (Команда == IDOK ||
					Команда == IDCANCEL)
				{
					readonly
					Фреймворк::BOOL
					Результат =
					Фреймворк::EndDialog(Диалог_О_Программе::Описатель, Команда);

					if (!Результат)
					{
						Диалог_О_Программе::Исключение Исключение;

						Исключение.Сообщение = L"Ошибка в EndDialog()";

						Исключение.GetLastError = Фреймворк::GetLastError();

						Исключение.Параметры_Указатели[0] = Диалог_О_Программе::Описатель;

						Исключение.Параметры_Uint64[0] = Команда;

						Исключение.Файл = __FILEW__;

						Исключение.Номер_Строки = __LINE__;

						throw Исключение;
					}




					Диалог_О_Программе::Описатель =
					null;




					return
					(Фреймворк::INT_PTR)
					TRUE;
				}

				break;
			}
		}




		return
		(Фреймворк::INT_PTR)
		FALSE;
	}




	proc
	Показать()
	{
		if (Диалог_О_Программе::Описатель != null)
		{
			readonly
			Фреймворк::BOOL
			Результат =
			Фреймворк::SetForegroundWindow(Диалог_О_Программе::Описатель);

			if (!Результат)
			{
				Диалог_О_Программе::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SetForegroundWindow()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Диалог_О_Программе::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}
		else
		{
			readonly
			Фреймворк::HWND
			Описатель_Диалога =
			Фреймворк::CreateDialogParamW
			(
				EasyType::Описатель_Экземпляра,
				(readonly uni_16_le *)IDD_ABOUT,
				null,
				Оконная_Процедура_Диалога,
				0
			);

			if (Описатель_Диалога == null)
			{
				Диалог_О_Программе::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в CreateDialogParamW()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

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

			Фреймворк::ShowWindow(Описатель_Диалога, SW_SHOWNORMAL);
		}
	}
}
