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
	Ascii_7
	{
		uint
		Длина_В_Байтах(readonly ascii7 * readonly Строка_Ascii_7)
		{
			return
			Фреймворк::strlen(Строка_Ascii_7);
		}
	}
}
