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




#include "Журнал.h"
#include "Журнал.Исключение.h"
#include "Журнал.Строка.h"
#include "Журнал.Записать_Строку_Ascii_7.h"
#include "Журнал.Записать_Строку_Uni_16_Le.h"
#include "Память.h"




namespace
Журнал
{
	proc
	Записать_Строку
	(
		readonly ::Файл::Описатель Описатель,
		readonly Журнал::Строка * readonly Строка
	)
	{
		if (Описатель == null)
		{
			Журнал::Исключение Исключение;

			Исключение.Сообщение = L"Описатель == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Строка == null)
		{
			Журнал::Исключение Исключение;

			Исключение.Сообщение = L"Строка == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		if (Строка->Кодировка == ::Строка::Кодировка::Ascii_7)
		{
			readonly
			ascii7 *
			readonly
			Строка_Ascii_7 =
			(readonly ascii7 *)
			Строка->Указатель;




			Журнал::Записать_Строку_Ascii_7
			(
				Описатель,			// readonly Файл::Описатель Описатель
				Строка_Ascii_7		// readonly ascii7 * readonly Строка_Ascii_7
			);
		}
		else if (Строка->Кодировка == ::Строка::Кодировка::Uni_16_Le)
		{
			readonly
			uni_16_le *
			readonly
			Строка_Uni_16_Le =
			(readonly uni_16_le *)
			Строка->Указатель;




			Журнал::Записать_Строку_Uni_16_Le
			(
				Описатель,				// readonly Файл::Описатель Описатель
				Строка_Uni_16_Le		// readonly uni_16_le * readonly Строка_Uni_16_Le
			);
		}
		else
		{
			readonly
			uni_16_le *
			readonly
			Неизвестная_Кодировка =
			L"Запись строки в указанной кодировке не реализована";




			Журнал::Записать_Строку_Uni_16_Le
			(
				Описатель,					// readonly Файл::Описатель Описатель
				Неизвестная_Кодировка		// readonly uni_16_le * readonly Строка_Uni_16_Le
			);
		}
	}
}
