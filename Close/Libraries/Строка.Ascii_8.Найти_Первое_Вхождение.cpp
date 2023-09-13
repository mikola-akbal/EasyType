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
	Ascii_8
	{
		readonly
		ascii8 *
		Найти_Первое_Вхождение
		(
			readonly ascii8 * readonly Строка,
			readonly ascii8 * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			ascii8 *
			Первое_Вхождение =
			Фреймворк::strstr
			(
				Строка,			// const char * str
				Подстрока		// const char * strSearch
			);




			return
			Первое_Вхождение;
		}




		ascii8 *
		Найти_Первое_Вхождение
		(
			ascii8 * readonly Строка,
			readonly ascii8 * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			ascii8 *
			Первое_Вхождение =
			Фреймворк::strstr
			(
				Строка,			// char * str
				Подстрока		// const char * strSearch
			);




			return
			Первое_Вхождение;
		}
	}
}
