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




#include "Иконка_В_Трее.h"
#include "Состояние_EasyType.h"




namespace
Окно_Переднего_Плана
{
	proc
	Обновить_Состояние_EasyType()
	{
		readonly
		Фреймворк::HWND
		Окно_Переднего_Плана =
		Фреймворк::GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		 * 
		 * В этом случае, оставляем иконку без изменений.
		 * Иначе, при сворачивании окна мелькает иконка неизвестной раскладки.
		 * Что отвлекает внимание. Что несущественно, потому что при сворачивании окна ввода нет.
		*/
		if (Окно_Переднего_Плана == null)
		{
			return;
		}




		readonly
		Фреймворк::DWORD
		Id_Потока =
		GetWindowThreadProcessId
		(
			Окно_Переднего_Плана,	// [in]            HWND    hWnd
			null					// [out, optional] LPDWORD lpdwProcessId
		);

		if (Id_Потока == 0)
		{
			readonly
			Фреймворк::DWORD
			Последняя_Ошибка =
			Фреймворк::GetLastError();

			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				// К моменту запроса окно уже может быть разрушено

				return;
			}




			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetWindowThreadProcessId()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Окно_Переднего_Плана;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Состояние_EasyType::Обновить
		(
			Id_Потока,		// readonly uint32 Id_Потока_Ввода
			0,				// readonly uint32 Раскладка_Клавиатуры
			0				// readonly uint8 Битность
		);
	}
}
