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
		uint
		Длина_В_Байтах(readonly ascii8 * readonly Строка_Ascii_8)
		{
			return
			Фреймворк::strlen(Строка_Ascii_8);
		}
	}
}
