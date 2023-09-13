namespace
Фреймворк
{
	#ifndef Stdlib_H

		#define Stdlib_H

		#include <stdlib.h>

	#endif
}




#include "Строка.h"




namespace
Строка
{
	namespace
	Преобразование
	{
		uint64
		Строка_В_Uint64
		(
			readonly uni_16_le * readonly Строка,
			readonly uint8 Основание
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

			if (Основание <  2 ||
				Основание > 36)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Основание <  2 || Основание > 36";

				Исключение.Параметры_Uint64[0] = Основание;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::_set_errno(0);




			readonly
			unsigned long long
			Результат =
			Фреймворк::wcstoull
			(
				Строка,			// const wchar_t * strSource
				null,			// wchar_t ** endptr
				Основание		// int base
			);




			readonly
			int
			Errno =
			*Фреймворк::_errno();




			if (Errno != 0)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в wcstoull() - Errno != 0";

				Исключение.Errno = Errno;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			Результат;
		}




		uint64
		Строка_В_Uint64
		(
			readonly ascii8 * readonly Строка,
			readonly uint8 Основание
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

			if (Основание <  2 ||
				Основание > 36)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Основание <  2 || Основание > 36";

				Исключение.Параметры_Uint64[0] = Основание;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::_set_errno(0);




			readonly
			unsigned long long
			Результат =
			Фреймворк::strtoull
			(
				Строка,			// const char * strSource
				null,			// char ** endptr
				Основание		// int base
			);




			readonly
			int
			Errno =
			*Фреймворк::_errno();




			if (Errno != 0)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в strtoull() - Errno != 0";

				Исключение.Errno = Errno;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			return
			Результат;
		}
	}
}
