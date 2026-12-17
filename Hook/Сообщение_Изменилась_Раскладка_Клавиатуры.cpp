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
#include "Libraries\Сокет.h"
#include "Libraries\Поток.h"
#include "Libraries\Журнал.h"
#include "Libraries\Строка.h"
#include "Libraries\Событие.h"




#include "..\Коммуникация\Коммуникация.h"




#include "Сообщение_Изменилась_Раскладка_Клавиатуры.h"




namespace
Сообщение_Изменилась_Раскладка_Клавиатуры
{
	proc
	Отправить()
	{
		readonly
		Фреймворк::HWND
		Описатель_Окна =
		Фреймворк::FindWindowW
		(
			Коммуникация::EasyType::Имя_Оконного_Класса,		// [in, optional] LPCWSTR lpClassName
			null												// [in, optional] LPCWSTR lpWindowName
		);




		if (Описатель_Окна == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Не удалось найти окно EasyType";

			Исключение.Параметры_Uni_16_Le[0] = Коммуникация::EasyType::Имя_Оконного_Класса;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			Описатель_Окна,															// [in] HWND   hWnd
			Коммуникация::EasyType::Сообщение_Изменилась_Раскладка_Клавиатуры,		// [in] UINT   Msg
			0,																		// [in] WPARAM wParam
			0																		// [in] LPARAM lParam
		);




		// Сообщение "Изменилась раскладка клавиатуры"
		// В случае успеха должно вернуть 0

		if (Результат != 0)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(Коммуникация::EasyType::Сообщение_Изменилась_Раскладка_Клавиатуры)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель_Окна;

			Исключение.Параметры_Uint64[0] = Коммуникация::EasyType::Сообщение_Изменилась_Раскладка_Клавиатуры;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
