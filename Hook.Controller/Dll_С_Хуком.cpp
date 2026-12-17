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




namespace
Dll_С_Хуком
{
	#if defined(_WIN64)
		#define Имя_Файла (L"Hook.64.dll")

		#define Keyboard_Procedure_Имя ("Keyboard_Procedure")
	#else
		#define Имя_Файла (L"Hook.32.dll")

		#define Keyboard_Procedure_Имя ("_Keyboard_Procedure@12")
	#endif




	/// <summary>
	/// Флаг, показывающий, что Dll с хуком загружена
	/// </summary>
	static
	bool
	Загружена =
	false;




	Фреймворк::HMODULE
	Описатель =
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
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadLibraryW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Имя_Файла;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Keyboard_Procedure =
		(Фреймворк::HOOKPROC)
		Фреймворк::GetProcAddress(Описатель, Keyboard_Procedure_Имя);

		if (Keyboard_Procedure == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetProcAddress()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Параметры_Ascii_7[0] = Keyboard_Procedure_Имя;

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
			Исключение Исключение;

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
