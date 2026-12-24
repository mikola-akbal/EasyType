namespace
Фреймворк
{
	#ifndef Stdlib_H

		#define Stdlib_H

		#include <stdlib.h>

	#endif
}




#include "Память.h"




namespace
Память
{
	proc
	Освободить(generic * readonly Указатель_На_Блок)
	{
		if (Указатель_На_Блок == null)
		{
			Память::Исключение Исключение;

			Исключение.Сообщение = L"Указатель_На_Блок == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Фреймворк::_aligned_free(Указатель_На_Блок);
	}
}
