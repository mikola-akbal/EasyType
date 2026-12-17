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
	Uni_8
	{
		uint
		Длина_В_Байтах(readonly byte * readonly Строка_Uni_8)
		{
			return
			Фреймворк::strlen((readonly char *)Строка_Uni_8);
		}
	}
}
