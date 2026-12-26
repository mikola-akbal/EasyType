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
#include "Libraries\Исключение.h"




#include "Dll_С_Хуками.h"




namespace
Dll_С_Хуками
{
	#if defined(_M_AMD64)

		#define Имя_Файла (L"Hook.64.dll")

		#define Имя_Low_Level_Keyboard_Procedure ("Low_Level_Keyboard_Procedure")

		#define Имя_Keyboard_Procedure ("Keyboard_Procedure")

	#elif defined(_M_IX86)

		#define Имя_Файла (L"Hook.32.dll")

		#define Имя_Low_Level_Keyboard_Procedure ("_Low_Level_Keyboard_Procedure@12")

		#define Имя_Keyboard_Procedure ("_Keyboard_Procedure@12")

	#endif




	/// <summary>
	/// Флаг, показывающий, что Dll с хуками загружена
	/// </summary>
	static
	bool
	Загружена =
	false;




	Фреймворк::HMODULE
	Описатель =
	null;




	Фреймворк::HOOKPROC
	Low_Level_Keyboard_Procedure =
	null;




	Фреймворк::HOOKPROC
	Keyboard_Procedure =
	null;




	proc
	Загрузить()
	{
		if (Загружена == true)
		{
			return;
		}




		Описатель =
		Фреймворк::LoadLibraryW(Имя_Файла);

		if (Описатель == null)
		{
			Dll_С_Хуками::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadLibraryW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Имя_Файла;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Low_Level_Keyboard_Procedure =
		(Фреймворк::HOOKPROC)
		Фреймворк::GetProcAddress(Описатель, Имя_Low_Level_Keyboard_Procedure);

		if (Low_Level_Keyboard_Procedure == null)
		{
			Dll_С_Хуками::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetProcAddress()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Параметры_Ascii_7[0] = Имя_Low_Level_Keyboard_Procedure;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Keyboard_Procedure =
		(Фреймворк::HOOKPROC)
		Фреймворк::GetProcAddress(Описатель, Имя_Keyboard_Procedure);

		if (Keyboard_Procedure == null)
		{
			Dll_С_Хуками::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetProcAddress()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Параметры_Ascii_7[0] = Имя_Keyboard_Procedure;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Загружена =
		true;
	}




	proc
	Освободить()
	{
		if (Загружена == false)
		{
			return;
		}




		Фреймворк::BOOL
		Результат =
		Фреймворк::FreeLibrary(Описатель);

		if (!Результат)
		{
			Dll_С_Хуками::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в FreeLibrary()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Загружена =
		false;
	}
}
