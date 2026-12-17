namespace
Фреймворк
{
	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif
}




#include "Строка.h"




namespace
Строка
{
	namespace
	Uni_16_Le
	{
		bool
		Одинаковые
		(
			readonly uni_16_le * readonly Строка_0,
			readonly uni_16_le * readonly Строка_1
		)
		{
			if (Строка_0 == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка_0 == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Строка_1 == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка_1 == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			int
			Результат =
			Фреймворк::wcscmp
			(
				Строка_0,		// const wchar_t * string1
				Строка_1		// const wchar_t * string2
			);




			if (Результат == 0)
			{
				return
				true;
			}
			else
			{
				return
				false;
			}
		}
	}
}
