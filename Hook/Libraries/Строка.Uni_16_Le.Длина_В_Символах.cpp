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
		uint
		Длина_В_Символах(readonly uni_16_le * readonly Строка_Uni_16_Le)
		{
			return
			Фреймворк::wcslen(Строка_Uni_16_Le);
		}
	}
}
