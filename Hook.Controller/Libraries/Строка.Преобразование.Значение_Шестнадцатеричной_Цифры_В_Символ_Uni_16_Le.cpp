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




#include "Строка.h"




namespace
Строка
{
	namespace
	Преобразование
	{
		uni_16_le
		Значение_Шестнадцатеричной_Цифры_В_Символ_Uni_16_Le
		(
			readonly byte Значение,
			readonly bool Регистр
		)
		{
			readonly
			ascii7
			Символ_Ascii_7 =
			Значение_Шестнадцатеричной_Цифры_В_Символ_Ascii_7
			(
				Значение,		// readonly byte Значение
				Регистр			// readonly bool Регистр
			);




			return
			(uni_16_le)
			(uint16)
			(uint8)
			Символ_Ascii_7;
		}
	}
}
