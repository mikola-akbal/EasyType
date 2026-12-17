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
		readonly
		uni_16_le *
		Найти_Первое_Вхождение
		(
			readonly uni_16_le * readonly Строка,
			readonly uni_16_le * readonly Подстрока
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
			uni_16_le *
			Первое_Вхождение =
			Фреймворк::wcsstr
			(
				Строка,			// const wchar_t * str
				Подстрока		// const wchar_t * strSearch
			);




			return
			Первое_Вхождение;
		}




		uni_16_le *
		Найти_Первое_Вхождение
		(
			uni_16_le * readonly Строка,
			readonly uni_16_le * readonly Подстрока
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




			uni_16_le *
			readonly
			Первое_Вхождение =
			Фреймворк::wcsstr
			(
				Строка,			// wchar_t * str
				Подстрока		// const wchar_t * strSearch
			);




			return
			Первое_Вхождение;
		}
	}
}
