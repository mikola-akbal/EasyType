namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Commdlg_H

		#define Commdlg_H

		#include <commdlg.h>

	#endif
}




#include "Журнал.h"




namespace
Журнал
{
	/// <summary>
	/// Ошибки общего диалога
	/// </summary>
	namespace
	Ошибки_Общего_Диалога
	{
		static
		readonly
		ascii7 *
		Имена_0001_000C[] =
		{
			"CDERR_STRUCTSIZE",			// 0x0001
			"CDERR_INITIALIZATION",		// 0x0002
			"CDERR_NOTEMPLATE",			// 0x0003
			"CDERR_NOHINSTANCE",		// 0x0004
			"CDERR_LOADSTRFAILURE",		// 0x0005
			"CDERR_FINDRESFAILURE",		// 0x0006
			"CDERR_LOADRESFAILURE",		// 0x0007
			"CDERR_LOCKRESFAILURE",		// 0x0008
			"CDERR_MEMALLOCFAILURE",	// 0x0009
			"CDERR_MEMLOCKFAILURE",		// 0x000A
			"CDERR_NOHOOK",				// 0x000B
			"CDERR_REGISTERMSGFAIL"		// 0x000C
		};




		static
		readonly
		ascii7 *
		Сообщения_0001_000C[] =
		{
			// 0x0001
			"The lStructSize member of the initialization structure for the corresponding common dialog box is invalid.",
			// 0x0002
			"The common dialog box function failed during initialization. This error often occurs when sufficient memory is not available.",
			// 0x0003
			"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding template.",
			// 0x0004
			"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding instance handle.",
			// 0x0005
			"The common dialog box function failed to load a specified string.",
			// 0x0006
			"The common dialog box function failed to find a specified resource.",
			// 0x0007
			"The common dialog box function failed to load a specified resource.",
			// 0x0008
			"The common dialog box function failed to lock a specified resource.",
			// 0x0009
			"The common dialog box function was unable to allocate memory for internal structures.",
			// 0x000A
			"The common dialog box function was unable to lock the memory associated with a handle.",
			// 0x000B
			"The ENABLEHOOK flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a pointer to a corresponding hook procedure.",
			// 0x000C
			"The RegisterWindowMessage function returned an error code when it was called by the common dialog box function."
		};




		static
		readonly
		ascii7 *
		Имена_1001_100C[] =
		{
			"PDERR_SETUPFAILURE",		// 0x1001
			"PDERR_PARSEFAILURE",		// 0x1002
			"PDERR_RETDEFFAILURE",		// 0x1003
			"PDERR_LOADDRVFAILURE",		// 0x1004
			"PDERR_GETDEVMODEFAIL",		// 0x1005
			"PDERR_INITFAILURE",		// 0x1006
			"PDERR_NODEVICES",			// 0x1007
			"PDERR_NODEFAULTPRN",		// 0x1008
			"PDERR_DNDMMISMATCH",		// 0x1009
			"PDERR_CREATEICFAILURE",	// 0x100A
			"PDERR_PRINTERNOTFOUND",	// 0x100B
			"PDERR_DEFAULTDIFFERENT"	// 0x100C
		};




		static
		readonly
		ascii7 *
		Сообщения_1001_100C[] =
		{
			// 0x1001
			"The PrintDlg function failed to load the required resources.",
			// 0x1002
			"The PrintDlg function failed to parse the strings in the [devices] section of the WIN.INI file.",
			// 0x1003
			"The PD_RETURNDEFAULT flag was specified in the Flags member of the PRINTDLG structure, but the hDevMode or hDevNames member was not NULL.",
			// 0x1004
			"The PrintDlg function failed to load the device driver for the specified printer.",
			// 0x1005
			"The printer driver failed to initialize a DEVMODE structure.",
			// 0x1006
			"The PrintDlg function failed during initialization, and there is no more specific extended error code to describe the failure. This is the generic default error code for the function.",
			// 0x1007
			"No printer drivers were found.",
			// 0x1008
			"A default printer does not exist.",
			// 0x1009
			"The data in the DEVMODE and DEVNAMES structures describes two different printers.",
			// 0x100A
			"The PrintDlg function failed when it attempted to create an information context.",
			// 0x100B
			"The [devices] section of the WIN.INI file did not contain an entry for the requested printer.",
			// 0x100C
			"You called the PrintDlg function with the DN_DEFAULTPRN flag specified in the wDefault member of the DEVNAMES structure, but the printer described by the other structure members did not match the current default printer. This error occurs when you store the DEVNAMES structure, and the user changes the default printer by using the Control Panel.	To use the printer described by the DEVNAMES structure, clear the DN_DEFAULTPRN flag and call PrintDlg again. To use the default printer, replace the DEVNAMES structure(and the structure, if one exists) with NULL; and call PrintDlg again."
		};




		static
		readonly
		ascii7 *
		Имена_2001_2002[] =
		{
			"CFERR_NOFONTS",			// 0x2001
			"CFERR_MAXLESSTHANMIN"		// 0x2002
		};




		static
		readonly
		ascii7 *
		Сообщения_2001_2002[] =
		{
			// 0x2001
			"No fonts exist.",
			// 0x2002
			"The size specified in the nSizeMax member of the CHOOSEFONT structure is less than the size specified in the nSizeMin member."
		};




		static
		readonly
		ascii7 *
		Имена_3001_3003[] =
		{
			"FNERR_SUBCLASSFAILURE",	// 0x3001
			"FNERR_INVALIDFILENAME",	// 0x3002
			"FNERR_BUFFERTOOSMALL"		// 0x3003
		};




		static
		readonly
		ascii7 *
		Сообщения_3001_3003[] =
		{
			// 0x3001
			"An attempt to subclass a list box failed because sufficient memory was not available.",
			// 0x3002
			"A file name is invalid.",
			// 0x3003
			"The buffer pointed to by the lpstrFile member of the OPENFILENAME structure is too small for the file name specified by the user. The first two bytes of the lpstrFile buffer contain an integer value specifying the size required to receive the full name, in characters."
		};




		static
		readonly
		ascii7 *
		Имя_4001 = "FRERR_BUFFERLENGTHZERO";




		static
		readonly
		ascii7 *
		Сообщение_4001 = "A member of the FINDREPLACE structure points to an invalid buffer.";




		static
		readonly
		ascii7 *
		Имя_FFFF = "CDERR_DIALOGFAILURE";




		static
		readonly
		ascii7 *
		Сообщение_FFFF = "The dialog box could not be created. The common dialog box function's call to the DialogBox function failed. For example, this error occurs if the common dialog box call specifies an invalid window handle.";
	}




	proc
	Запись_CommDlgExtendedError()
	{
		try
		{
			readonly
			uint32
			Код_Ошибки =
			Фреймворк::CommDlgExtendedError();




			Запись(L"CommDlgExtendedError() = ", Код_Ошибки);




			readonly
			ascii7 *
			Имя =
			null;

			if (Код_Ошибки >= 0x0001 && Код_Ошибки <= 0x000C)
			{
				Имя = Ошибки_Общего_Диалога::Имена_0001_000C[Код_Ошибки - 0x0001];
			}
			else if (Код_Ошибки >= 0x1001 && Код_Ошибки <= 0x100C)
			{
				Имя = Ошибки_Общего_Диалога::Имена_1001_100C[Код_Ошибки - 0x1001];
			}
			else if (Код_Ошибки >= 0x2001 && Код_Ошибки <= 0x2002)
			{
				Имя = Ошибки_Общего_Диалога::Имена_2001_2002[Код_Ошибки - 0x2001];
			}
			else if (Код_Ошибки >= 0x3001 && Код_Ошибки <= 0x3003)
			{
				Имя = Ошибки_Общего_Диалога::Имена_3001_3003[Код_Ошибки - 0x3001];
			}
			else if (Код_Ошибки == 0x4001)
			{
				Имя = Ошибки_Общего_Диалога::Имя_4001;
			}
			else if (Код_Ошибки == 0xFFFF)
			{
				Имя = Ошибки_Общего_Диалога::Имя_FFFF;
			}




			if (Имя != null)
			{
				Запись(L"Имя ошибки общего диалога = ", Имя);
			}




			readonly
			ascii7 *
			Сообщение =
			null;

			if (Код_Ошибки >= 0x0001 && Код_Ошибки <= 0x000C)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_0001_000C[Код_Ошибки - 0x0001];
			}
			else if (Код_Ошибки >= 0x1001 && Код_Ошибки <= 0x100C)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_1001_100C[Код_Ошибки - 0x1001];
			}
			else if (Код_Ошибки >= 0x2001 && Код_Ошибки <= 0x2002)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_2001_2002[Код_Ошибки - 0x2001];
			}
			else if (Код_Ошибки >= 0x3001 && Код_Ошибки <= 0x3003)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_3001_3003[Код_Ошибки - 0x3001];
			}
			else if (Код_Ошибки == 0x4001)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщение_4001;
			}
			else if (Код_Ошибки == 0xFFFF)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщение_FFFF;
			}




			if (Сообщение != null)
			{
				Запись(L"Сообщение ошибки общего диалога = ", Сообщение);
			}
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}
}
