namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Units\errors.h"




#include ".\Транслитерация.Раскладки.h"




#define VK_0 (0x30)
#define VK_1 (0x31)
#define VK_2 (0x32)
#define VK_3 (0x33)
#define VK_4 (0x34)
#define VK_5 (0x35)
#define VK_6 (0x36)
#define VK_7 (0x37)
#define VK_8 (0x38)
#define VK_9 (0x39)




#define VK_A (0x41)
#define VK_B (0x42)
#define VK_C (0x43)
#define VK_D (0x44)
#define VK_E (0x45)
#define VK_F (0x46)
#define VK_G (0x47)
#define VK_H (0x48)
#define VK_I (0x49)
#define VK_J (0x4A)
#define VK_K (0x4B)
#define VK_L (0x4C)
#define VK_M (0x4D)
#define VK_N (0x4E)
#define VK_O (0x4F)
#define VK_P (0x50)
#define VK_Q (0x51)
#define VK_R (0x52)
#define VK_S (0x53)
#define VK_T (0x54)
#define VK_U (0x55)
#define VK_V (0x56)
#define VK_W (0x57)
#define VK_X (0x58)
#define VK_Y (0x59)
#define VK_Z (0x5A)




// Порядок клавиш:
// 
// DELL Inspiron 1525
// Microsoft Keyboard Layout Creator
// От верхней строки к нижней
// Слева направо




namespace Транслитерация
{
	namespace Раскладки
	{
		readonly uint32 Количество = 4;




		readonly Раскладка Раскладки[Количество]
		{

			/* Украинская расширенная */

			Раскладка
			{
				// Id
				L"00020422",

				// Количество_Соответствий
				101,

				// Соответствия
				{	//				Shift	Ctrl	Alt		Клавиша			Символы
					Соответствие {	false,	false,	false,	VK_OEM_3,		L"'" },
					Соответствие {	true,	false,	false,	VK_OEM_3,		L"₴" },

					Соответствие {	false,	false,	false,	VK_1,			L"1" },
					Соответствие {	true,	false,	false,	VK_1,			L"!" },

					Соответствие {	false,	false,	false,	VK_2,			L"2" },
					Соответствие {	true,	false,	false,	VK_2,			L"\"" },

					Соответствие {	false,	false,	false,	VK_3,			L"3" },
					Соответствие {	true,	false,	false,	VK_3,			L"№" },

					Соответствие {	false,	false,	false,	VK_4,			L"4" },
					Соответствие {	true,	false,	false,	VK_4,			L";" },

					Соответствие {	false,	false,	false,	VK_5,			L"5" },
					Соответствие {	true,	false,	false,	VK_5,			L"%" },

					Соответствие {	false,	false,	false,	VK_6,			L"6" },
					Соответствие {	true,	false,	false,	VK_6,			L":" },

					Соответствие {	false,	false,	false,	VK_7,			L"7" },
					Соответствие {	true,	false,	false,	VK_7,			L"?" },

					Соответствие {	false,	false,	false,	VK_8,			L"8" },
					Соответствие {	true,	false,	false,	VK_8,			L"*" },

					Соответствие {	false,	false,	false,	VK_9,			L"9" },
					Соответствие {	true,	false,	false,	VK_9,			L"(" },

					Соответствие {	false,	false,	false,	VK_0,			L"0" },
					Соответствие {	true,	false,	false,	VK_0,			L")" },

					Соответствие {	false,	false,	false,	VK_OEM_MINUS,	L"-" },
					Соответствие {	true,	false,	false,	VK_OEM_MINUS,	L"_" },

					Соответствие {	false,	false,	false,	VK_OEM_PLUS,	L"=" },
					Соответствие {	true,	false,	false,	VK_OEM_PLUS,	L"+" },

					Соответствие {	false,	false,	false,	VK_Q,			L"й" },
					Соответствие {	true,	false,	false,	VK_Q,			L"Й" },

					Соответствие {	false,	false,	false,	VK_W,			L"ц" },
					Соответствие {	true,	false,	false,	VK_W,			L"Ц" },

					Соответствие {	false,	false,	false,	VK_E,			L"у" },
					Соответствие {	true,	false,	false,	VK_E,			L"У" },

					Соответствие {	false,	false,	false,	VK_R,			L"к" },
					Соответствие {	true,	false,	false,	VK_R,			L"К" },

					Соответствие {	false,	false,	false,	VK_T,			L"е" },
					Соответствие {	true,	false,	false,	VK_T,			L"Е" },

					Соответствие {	false,	false,	false,	VK_Y,			L"н" },
					Соответствие {	true,	false,	false,	VK_Y,			L"Н" },

					Соответствие {	false,	false,	false,	VK_U,			L"г" },
					Соответствие {	true,	false,	false,	VK_U,			L"Г" },

					Соответствие {	false,	true,	true,	VK_U,			L"ґ" },
					Соответствие {	true,	true,	true,	VK_U,			L"Ґ" },

					Соответствие {	false,	false,	false,	VK_I,			L"ш" },
					Соответствие {	true,	false,	false,	VK_I,			L"Ш" },

					Соответствие {	false,	false,	false,	VK_O,			L"щ" },
					Соответствие {	true,	false,	false,	VK_O,			L"Щ" },

					Соответствие {	false,	false,	false,	VK_P,			L"з" },
					Соответствие {	true,	false,	false,	VK_P,			L"З" },

					Соответствие {	false,	false,	false,	VK_OEM_4,		L"х" },
					Соответствие {	true,	false,	false,	VK_OEM_4,		L"Х" },

					Соответствие {	false,	false,	false,	VK_OEM_6,		L"ї" },
					Соответствие {	true,	false,	false,	VK_OEM_6,		L"Ї" },

					Соответствие {	false,	false,	false,	VK_OEM_5,		L"\\" },
					Соответствие {	true,	false,	false,	VK_OEM_5,		L"/" },

					Соответствие {	false,	false,	false,	VK_A,			L"ф" },
					Соответствие {	true,	false,	false,	VK_A,			L"Ф" },

					Соответствие {	false,	false,	false,	VK_S,			L"і" },
					Соответствие {	true,	false,	false,	VK_S,			L"І" },

					Соответствие {	false,	false,	false,	VK_D,			L"в" },
					Соответствие {	true,	false,	false,	VK_D,			L"В" },

					Соответствие {	false,	false,	false,	VK_F,			L"а" },
					Соответствие {	true,	false,	false,	VK_F,			L"А" },

					Соответствие {	false,	false,	false,	VK_G,			L"п" },
					Соответствие {	true,	false,	false,	VK_G,			L"П" },

					Соответствие {	false,	false,	false,	VK_H,			L"р" },
					Соответствие {	true,	false,	false,	VK_H,			L"Р" },

					Соответствие {	false,	false,	false,	VK_J,			L"о" },
					Соответствие {	true,	false,	false,	VK_J,			L"О" },

					Соответствие {	false,	false,	false,	VK_K,			L"л" },
					Соответствие {	true,	false,	false,	VK_K,			L"Л" },

					Соответствие {	false,	false,	false,	VK_L,			L"д" },
					Соответствие {	true,	false,	false,	VK_L,			L"Д" },

					Соответствие {	false,	false,	false,	VK_OEM_1,		L"ж" },
					Соответствие {	true,	false,	false,	VK_OEM_1,		L"Ж" },

					Соответствие {	false,	false,	false,	VK_OEM_7,		L"є" },
					Соответствие {	true,	false,	false,	VK_OEM_7,		L"Є" },

					Соответствие {	false,	false,	false,	VK_OEM_102,		L"ґ" },
					Соответствие {	true,	false,	false,	VK_OEM_102,		L"ґ" },

					Соответствие {	false,	false,	false,	VK_Z,			L"я" },
					Соответствие {	true,	false,	false,	VK_Z,			L"Я" },

					Соответствие {	false,	false,	false,	VK_X,			L"ч" },
					Соответствие {	true,	false,	false,	VK_X,			L"Ч" },

					Соответствие {	false,	false,	false,	VK_C,			L"с" },
					Соответствие {	true,	false,	false,	VK_C,			L"С" },

					Соответствие {	false,	false,	false,	VK_V,			L"м" },
					Соответствие {	true,	false,	false,	VK_V,			L"М" },

					Соответствие {	false,	false,	false,	VK_B,			L"и" },
					Соответствие {	true,	false,	false,	VK_B,			L"И" },

					Соответствие {	false,	false,	false,	VK_N,			L"т" },
					Соответствие {	true,	false,	false,	VK_N,			L"Т" },

					Соответствие {	false,	false,	false,	VK_M,			L"ь" },
					Соответствие {	true,	false,	false,	VK_M,			L"Ь" },

					Соответствие {	false,	false,	false,	VK_OEM_COMMA,	L"б" },
					Соответствие {	true,	false,	false,	VK_OEM_COMMA,	L"Б" },

					Соответствие {	false,	false,	false,	VK_OEM_PERIOD,	L"ю" },
					Соответствие {	true,	false,	false,	VK_OEM_PERIOD,	L"Ю" },

					Соответствие {	false,	false,	false,	VK_OEM_2,		L"." },
					Соответствие {	true,	false,	false,	VK_OEM_2,		L"," },

					Соответствие {	false,	false,	false,	VK_SPACE,		L" " },
					Соответствие {	true,	false,	false,	VK_SPACE,		L" " },

					Соответствие {	false,	false,	false,	VK_DECIMAL,		L"," },

				}
			},




			/* Английский США */

			Раскладка
			{
				// Id
				L"00000409",

				// Количество_Соответствий
				99,

				// Соответствия
				{	//				Shift	Ctrl	Alt		Клавиша			Символы
					Соответствие {	false,	false,	false,	VK_OEM_3,		L"`" },
					Соответствие {	true,	false,	false,	VK_OEM_3,		L"~" },

					Соответствие {	false,	false,	false,	VK_1,			L"1" },
					Соответствие {	true,	false,	false,	VK_1,			L"!" },

					Соответствие {	false,	false,	false,	VK_2,			L"2" },
					Соответствие {	true,	false,	false,	VK_2,			L"@" },

					Соответствие {	false,	false,	false,	VK_3,			L"3" },
					Соответствие {	true,	false,	false,	VK_3,			L"#" },

					Соответствие {	false,	false,	false,	VK_4,			L"4" },
					Соответствие {	true,	false,	false,	VK_4,			L"$" },

					Соответствие {	false,	false,	false,	VK_5,			L"5" },
					Соответствие {	true,	false,	false,	VK_5,			L"%" },

					Соответствие {	false,	false,	false,	VK_6,			L"6" },
					Соответствие {	true,	false,	false,	VK_6,			L"^" },

					Соответствие {	false,	false,	false,	VK_7,			L"7" },
					Соответствие {	true,	false,	false,	VK_7,			L"&" },

					Соответствие {	false,	false,	false,	VK_8,			L"8" },
					Соответствие {	true,	false,	false,	VK_8,			L"*" },

					Соответствие {	false,	false,	false,	VK_9,			L"9" },
					Соответствие {	true,	false,	false,	VK_9,			L"(" },

					Соответствие {	false,	false,	false,	VK_0,			L"0" },
					Соответствие {	true,	false,	false,	VK_0,			L")" },

					Соответствие {	false,	false,	false,	VK_OEM_MINUS,	L"-" },
					Соответствие {	true,	false,	false,	VK_OEM_MINUS,	L"_" },

					Соответствие {	false,	false,	false,	VK_OEM_PLUS,	L"=" },
					Соответствие {	true,	false,	false,	VK_OEM_PLUS,	L"+" },

					Соответствие {	false,	false,	false,	VK_Q,			L"q" },
					Соответствие {	true,	false,	false,	VK_Q,			L"Q" },

					Соответствие {	false,	false,	false,	VK_W,			L"w" },
					Соответствие {	true,	false,	false,	VK_W,			L"W" },

					Соответствие {	false,	false,	false,	VK_E,			L"e" },
					Соответствие {	true,	false,	false,	VK_E,			L"E" },

					Соответствие {	false,	false,	false,	VK_R,			L"r" },
					Соответствие {	true,	false,	false,	VK_R,			L"R" },

					Соответствие {	false,	false,	false,	VK_T,			L"t" },
					Соответствие {	true,	false,	false,	VK_T,			L"T" },

					Соответствие {	false,	false,	false,	VK_Y,			L"y" },
					Соответствие {	true,	false,	false,	VK_Y,			L"Y" },

					Соответствие {	false,	false,	false,	VK_U,			L"u" },
					Соответствие {	true,	false,	false,	VK_U,			L"U" },

					Соответствие {	false,	false,	false,	VK_I,			L"i" },
					Соответствие {	true,	false,	false,	VK_I,			L"I" },

					Соответствие {	false,	false,	false,	VK_O,			L"o" },
					Соответствие {	true,	false,	false,	VK_O,			L"O" },

					Соответствие {	false,	false,	false,	VK_P,			L"p" },
					Соответствие {	true,	false,	false,	VK_P,			L"P" },

					Соответствие {	false,	false,	false,	VK_OEM_4,		L"[" },
					Соответствие {	true,	false,	false,	VK_OEM_4,		L"{" },

					Соответствие {	false,	false,	false,	VK_OEM_6,		L"]" },
					Соответствие {	true,	false,	false,	VK_OEM_6,		L"}" },

					Соответствие {	false,	false,	false,	VK_OEM_5,		L"\\" },
					Соответствие {	true,	false,	false,	VK_OEM_5,		L"|" },

					Соответствие {	false,	false,	false,	VK_A,			L"a" },
					Соответствие {	true,	false,	false,	VK_A,			L"A" },

					Соответствие {	false,	false,	false,	VK_S,			L"s" },
					Соответствие {	true,	false,	false,	VK_S,			L"S" },

					Соответствие {	false,	false,	false,	VK_D,			L"d" },
					Соответствие {	true,	false,	false,	VK_D,			L"D" },

					Соответствие {	false,	false,	false,	VK_F,			L"f" },
					Соответствие {	true,	false,	false,	VK_F,			L"F" },

					Соответствие {	false,	false,	false,	VK_G,			L"g" },
					Соответствие {	true,	false,	false,	VK_G,			L"G" },

					Соответствие {	false,	false,	false,	VK_H,			L"h" },
					Соответствие {	true,	false,	false,	VK_H,			L"H" },

					Соответствие {	false,	false,	false,	VK_J,			L"j" },
					Соответствие {	true,	false,	false,	VK_J,			L"J" },

					Соответствие {	false,	false,	false,	VK_K,			L"k" },
					Соответствие {	true,	false,	false,	VK_K,			L"K" },

					Соответствие {	false,	false,	false,	VK_L,			L"l" },
					Соответствие {	true,	false,	false,	VK_L,			L"L" },

					Соответствие {	false,	false,	false,	VK_OEM_1,		L";" },
					Соответствие {	true,	false,	false,	VK_OEM_1,		L":" },

					Соответствие {	false,	false,	false,	VK_OEM_7,		L"'" },
					Соответствие {	true,	false,	false,	VK_OEM_7,		L"\"" },

					Соответствие {	false,	false,	false,	VK_OEM_102,		L"\\" },
					Соответствие {	true,	false,	false,	VK_OEM_102,		L"|" },

					Соответствие {	false,	false,	false,	VK_Z,			L"z" },
					Соответствие {	true,	false,	false,	VK_Z,			L"Z" },

					Соответствие {	false,	false,	false,	VK_X,			L"x" },
					Соответствие {	true,	false,	false,	VK_X,			L"X" },

					Соответствие {	false,	false,	false,	VK_C,			L"c" },
					Соответствие {	true,	false,	false,	VK_C,			L"C" },

					Соответствие {	false,	false,	false,	VK_V,			L"v" },
					Соответствие {	true,	false,	false,	VK_V,			L"V" },

					Соответствие {	false,	false,	false,	VK_B,			L"b" },
					Соответствие {	true,	false,	false,	VK_B,			L"B" },

					Соответствие {	false,	false,	false,	VK_N,			L"n" },
					Соответствие {	true,	false,	false,	VK_N,			L"N" },

					Соответствие {	false,	false,	false,	VK_M,			L"m" },
					Соответствие {	true,	false,	false,	VK_M,			L"M" },

					Соответствие {	false,	false,	false,	VK_OEM_COMMA,	L"," },
					Соответствие {	true,	false,	false,	VK_OEM_COMMA,	L"<" },

					Соответствие {	false,	false,	false,	VK_OEM_PERIOD,	L"." },
					Соответствие {	true,	false,	false,	VK_OEM_PERIOD,	L">" },

					Соответствие {	false,	false,	false,	VK_OEM_2,		L"/" },
					Соответствие {	true,	false,	false,	VK_OEM_2,		L"?" },

					Соответствие {	false,	false,	false,	VK_SPACE,		L" " },
					Соответствие {	true,	false,	false,	VK_SPACE,		L" " },

					Соответствие {	false,	false,	false,	VK_DECIMAL,		L"." },

				}
			},




			/* Русская */

			Раскладка
			{
				// Id
				L"00000419",

				// Количество_Соответствий
				100,

				// Соответствия
				{	//				Shift	Ctrl	Alt		Клавиша			Символы
					Соответствие {	false,	false,	false,	VK_OEM_3,		L"ё" },
					Соответствие {	true,	false,	false,	VK_OEM_3,		L"Ё" },

					Соответствие {	false,	false,	false,	VK_1,			L"1" },
					Соответствие {	true,	false,	false,	VK_1,			L"!" },

					Соответствие {	false,	false,	false,	VK_2,			L"2" },
					Соответствие {	true,	false,	false,	VK_2,			L"\"" },

					Соответствие {	false,	false,	false,	VK_3,			L"3" },
					Соответствие {	true,	false,	false,	VK_3,			L"№" },

					Соответствие {	false,	false,	false,	VK_4,			L"4" },
					Соответствие {	true,	false,	false,	VK_4,			L";" },

					Соответствие {	false,	false,	false,	VK_5,			L"5" },
					Соответствие {	true,	false,	false,	VK_5,			L"%" },

					Соответствие {	false,	false,	false,	VK_6,			L"6" },
					Соответствие {	true,	false,	false,	VK_6,			L":" },

					Соответствие {	false,	false,	false,	VK_7,			L"7" },
					Соответствие {	true,	false,	false,	VK_7,			L"?" },

					Соответствие {	false,	false,	false,	VK_8,			L"8" },
					Соответствие {	true,	false,	false,	VK_8,			L"*" },

					Соответствие {	false,	true,	true,	VK_8,			L"₽" },

					Соответствие {	false,	false,	false,	VK_9,			L"9" },
					Соответствие {	true,	false,	false,	VK_9,			L"(" },

					Соответствие {	false,	false,	false,	VK_0,			L"0" },
					Соответствие {	true,	false,	false,	VK_0,			L")" },

					Соответствие {	false,	false,	false,	VK_OEM_MINUS,	L"-" },
					Соответствие {	true,	false,	false,	VK_OEM_MINUS,	L"_" },

					Соответствие {	false,	false,	false,	VK_OEM_PLUS,	L"=" },
					Соответствие {	true,	false,	false,	VK_OEM_PLUS,	L"+" },

					Соответствие {	false,	false,	false,	VK_Q,			L"й" },
					Соответствие {	true,	false,	false,	VK_Q,			L"Й" },

					Соответствие {	false,	false,	false,	VK_W,			L"ц" },
					Соответствие {	true,	false,	false,	VK_W,			L"Ц" },

					Соответствие {	false,	false,	false,	VK_E,			L"у" },
					Соответствие {	true,	false,	false,	VK_E,			L"У" },

					Соответствие {	false,	false,	false,	VK_R,			L"к" },
					Соответствие {	true,	false,	false,	VK_R,			L"К" },

					Соответствие {	false,	false,	false,	VK_T,			L"е" },
					Соответствие {	true,	false,	false,	VK_T,			L"Е" },

					Соответствие {	false,	false,	false,	VK_Y,			L"н" },
					Соответствие {	true,	false,	false,	VK_Y,			L"Н" },

					Соответствие {	false,	false,	false,	VK_U,			L"г" },
					Соответствие {	true,	false,	false,	VK_U,			L"Г" },

					Соответствие {	false,	false,	false,	VK_I,			L"ш" },
					Соответствие {	true,	false,	false,	VK_I,			L"Ш" },

					Соответствие {	false,	false,	false,	VK_O,			L"щ" },
					Соответствие {	true,	false,	false,	VK_O,			L"Щ" },

					Соответствие {	false,	false,	false,	VK_P,			L"з" },
					Соответствие {	true,	false,	false,	VK_P,			L"З" },

					Соответствие {	false,	false,	false,	VK_OEM_4,		L"х" },
					Соответствие {	true,	false,	false,	VK_OEM_4,		L"Х" },

					Соответствие {	false,	false,	false,	VK_OEM_6,		L"ъ" },
					Соответствие {	true,	false,	false,	VK_OEM_6,		L"Ъ" },

					Соответствие {	false,	false,	false,	VK_OEM_5,		L"\\" },
					Соответствие {	true,	false,	false,	VK_OEM_5,		L"/" },

					Соответствие {	false,	false,	false,	VK_A,			L"ф" },
					Соответствие {	true,	false,	false,	VK_A,			L"Ф" },

					Соответствие {	false,	false,	false,	VK_S,			L"ы" },
					Соответствие {	true,	false,	false,	VK_S,			L"Ы" },

					Соответствие {	false,	false,	false,	VK_D,			L"в" },
					Соответствие {	true,	false,	false,	VK_D,			L"В" },

					Соответствие {	false,	false,	false,	VK_F,			L"а" },
					Соответствие {	true,	false,	false,	VK_F,			L"А" },

					Соответствие {	false,	false,	false,	VK_G,			L"п" },
					Соответствие {	true,	false,	false,	VK_G,			L"П" },

					Соответствие {	false,	false,	false,	VK_H,			L"р" },
					Соответствие {	true,	false,	false,	VK_H,			L"Р" },

					Соответствие {	false,	false,	false,	VK_J,			L"о" },
					Соответствие {	true,	false,	false,	VK_J,			L"О" },

					Соответствие {	false,	false,	false,	VK_K,			L"л" },
					Соответствие {	true,	false,	false,	VK_K,			L"Л" },

					Соответствие {	false,	false,	false,	VK_L,			L"д" },
					Соответствие {	true,	false,	false,	VK_L,			L"Д" },

					Соответствие {	false,	false,	false,	VK_OEM_1,		L"ж" },
					Соответствие {	true,	false,	false,	VK_OEM_1,		L"Ж" },

					Соответствие {	false,	false,	false,	VK_OEM_7,		L"э" },
					Соответствие {	true,	false,	false,	VK_OEM_7,		L"Э" },

					Соответствие {	false,	false,	false,	VK_OEM_102,		L"\\" },
					Соответствие {	true,	false,	false,	VK_OEM_102,		L"/" },

					Соответствие {	false,	false,	false,	VK_Z,			L"я" },
					Соответствие {	true,	false,	false,	VK_Z,			L"Я" },

					Соответствие {	false,	false,	false,	VK_X,			L"ч" },
					Соответствие {	true,	false,	false,	VK_X,			L"Ч" },

					Соответствие {	false,	false,	false,	VK_C,			L"с" },
					Соответствие {	true,	false,	false,	VK_C,			L"С" },

					Соответствие {	false,	false,	false,	VK_V,			L"м" },
					Соответствие {	true,	false,	false,	VK_V,			L"М" },

					Соответствие {	false,	false,	false,	VK_B,			L"и" },
					Соответствие {	true,	false,	false,	VK_B,			L"И" },

					Соответствие {	false,	false,	false,	VK_N,			L"т" },
					Соответствие {	true,	false,	false,	VK_N,			L"Т" },

					Соответствие {	false,	false,	false,	VK_M,			L"ь" },
					Соответствие {	true,	false,	false,	VK_M,			L"Ь" },

					Соответствие {	false,	false,	false,	VK_OEM_COMMA,	L"б" },
					Соответствие {	true,	false,	false,	VK_OEM_COMMA,	L"Б" },

					Соответствие {	false,	false,	false,	VK_OEM_PERIOD,	L"ю" },
					Соответствие {	true,	false,	false,	VK_OEM_PERIOD,	L"Ю" },

					Соответствие {	false,	false,	false,	VK_OEM_2,		L"." },
					Соответствие {	true,	false,	false,	VK_OEM_2,		L"," },

					Соответствие {	false,	false,	false,	VK_SPACE,		L" " },
					Соответствие {	true,	false,	false,	VK_SPACE,		L" " },

					Соответствие {	false,	false,	false,	VK_DECIMAL,		L"," },

				}
			},




			/* Живиця 1.2 */

			Раскладка
			{
				// Id
				L"a0000422",

				// Количество_Соответствий
				97,

				// Соответствия
				{	//				Shift	Ctrl	Alt		Клавиша			Символы
					Соответствие {	false,	false,	false,	VK_OEM_3,		L"ĝ" },
					Соответствие {	true,	false,	false,	VK_OEM_3,		L"Ĝ" },

					Соответствие {	false,	false,	false,	VK_1,			L"1" },
					Соответствие {	true,	false,	false,	VK_1,			L"!" },

					Соответствие {	false,	false,	false,	VK_2,			L"2" },
					Соответствие {	true,	false,	false,	VK_2,			L"\"" },

					Соответствие {	false,	false,	false,	VK_3,			L"3" },
					Соответствие {	true,	false,	false,	VK_3,			L"#" },

					Соответствие {	false,	false,	false,	VK_4,			L"4" },
					Соответствие {	true,	false,	false,	VK_4,			L";" },

					Соответствие {	false,	false,	false,	VK_5,			L"5" },
					Соответствие {	true,	false,	false,	VK_5,			L":" },

					Соответствие {	false,	false,	false,	VK_6,			L"6" },
					Соответствие {	true,	false,	false,	VK_6,			L"^" },

					Соответствие {	false,	false,	false,	VK_7,			L"7" },
					Соответствие {	true,	false,	false,	VK_7,			L"?" },

					Соответствие {	false,	false,	false,	VK_8,			L"8" },
					Соответствие {	true,	false,	false,	VK_8,			L"*" },

					Соответствие {	false,	false,	false,	VK_9,			L"9" },
					Соответствие {	true,	false,	false,	VK_9,			L"(" },

					Соответствие {	false,	false,	false,	VK_0,			L"0" },
					Соответствие {	true,	false,	false,	VK_0,			L")" },

					Соответствие {	false,	false,	false,	VK_OEM_MINUS,	L"-" },
					Соответствие {	true,	false,	false,	VK_OEM_MINUS,	L"_" },

					Соответствие {	false,	false,	false,	VK_OEM_PLUS,	L"=" },
					Соответствие {	true,	false,	false,	VK_OEM_PLUS,	L"+" },

					Соответствие {	false,	false,	false,	VK_Q,			L"ṡ" },
					Соответствие {	true,	false,	false,	VK_Q,			L"Ṡ" },

					Соответствие {	false,	false,	false,	VK_W,			L"s̈" },
					Соответствие {	true,	false,	false,	VK_W,			L"S̈" },

					Соответствие {	false,	false,	false,	VK_E,			L"é" },
					Соответствие {	true,	false,	false,	VK_E,			L"É" },

					Соответствие {	false,	false,	false,	VK_R,			L"r" },
					Соответствие {	true,	false,	false,	VK_R,			L"R" },

					Соответствие {	false,	false,	false,	VK_T,			L"t" },
					Соответствие {	true,	false,	false,	VK_T,			L"T" },

					Соответствие {	false,	false,	false,	VK_Y,			L"y" },
					Соответствие {	true,	false,	false,	VK_Y,			L"Y" },

					Соответствие {	false,	false,	false,	VK_U,			L"u" },
					Соответствие {	true,	false,	false,	VK_U,			L"U" },

					Соответствие {	false,	false,	false,	VK_I,			L"i" },
					Соответствие {	true,	false,	false,	VK_I,			L"I" },

					Соответствие {	false,	false,	false,	VK_O,			L"o" },
					Соответствие {	true,	false,	false,	VK_O,			L"O" },

					Соответствие {	false,	false,	false,	VK_P,			L"p" },
					Соответствие {	true,	false,	false,	VK_P,			L"P" },

					Соответствие {	false,	false,	false,	VK_OEM_4,		L"̆" },
					Соответствие {	true,	false,	false,	VK_OEM_4,		L"̆" },

					Соответствие {	false,	false,	false,	VK_OEM_6,		L"̄" },
					Соответствие {	true,	false,	false,	VK_OEM_6,		L"̄" },

					Соответствие {	false,	false,	false,	VK_OEM_5,		L"e" },
					Соответствие {	true,	false,	false,	VK_OEM_5,		L"E" },

					Соответствие {	false,	false,	false,	VK_A,			L"a" },
					Соответствие {	true,	false,	false,	VK_A,			L"A" },

					Соответствие {	false,	false,	false,	VK_S,			L"s" },
					Соответствие {	true,	false,	false,	VK_S,			L"S" },

					Соответствие {	false,	false,	false,	VK_D,			L"d" },
					Соответствие {	true,	false,	false,	VK_D,			L"D" },

					Соответствие {	false,	false,	false,	VK_F,			L"f" },
					Соответствие {	true,	false,	false,	VK_F,			L"F" },

					Соответствие {	false,	false,	false,	VK_G,			L"g" },
					Соответствие {	true,	false,	false,	VK_G,			L"G" },

					Соответствие {	false,	false,	false,	VK_H,			L"h" },
					Соответствие {	true,	false,	false,	VK_H,			L"H" },

					Соответствие {	false,	false,	false,	VK_J,			L"ȋ" },
					Соответствие {	true,	false,	false,	VK_J,			L"Ȋ" },

					Соответствие {	false,	false,	false,	VK_K,			L"k" },
					Соответствие {	true,	false,	false,	VK_K,			L"K" },

					Соответствие {	false,	false,	false,	VK_L,			L"l" },
					Соответствие {	true,	false,	false,	VK_L,			L"L" },

					Соответствие {	false,	false,	false,	VK_OEM_1,		L"z̈" },
					Соответствие {	true,	false,	false,	VK_OEM_1,		L"Z̈" },

					Соответствие {	false,	false,	false,	VK_OEM_7,		L"ĭ" },
					Соответствие {	true,	false,	false,	VK_OEM_7,		L"Ĭ" },

					Соответствие {	false,	false,	false,	VK_Z,			L"z" },
					Соответствие {	true,	false,	false,	VK_Z,			L"Z" },

					Соответствие {	false,	false,	false,	VK_X,			L"ċ" },
					Соответствие {	true,	false,	false,	VK_X,			L"Ċ" },

					Соответствие {	false,	false,	false,	VK_C,			L"c" },
					Соответствие {	true,	false,	false,	VK_C,			L"C" },

					Соответствие {	false,	false,	false,	VK_V,			L"v" },
					Соответствие {	true,	false,	false,	VK_V,			L"V" },

					Соответствие {	false,	false,	false,	VK_B,			L"b" },
					Соответствие {	true,	false,	false,	VK_B,			L"B" },

					Соответствие {	false,	false,	false,	VK_N,			L"n" },
					Соответствие {	true,	false,	false,	VK_N,			L"N" },

					Соответствие {	false,	false,	false,	VK_M,			L"m" },
					Соответствие {	true,	false,	false,	VK_M,			L"M" },

					Соответствие {	false,	false,	false,	VK_OEM_COMMA,	L"ŭ" },
					Соответствие {	true,	false,	false,	VK_OEM_COMMA,	L"Ŭ" },

					Соответствие {	false,	false,	false,	VK_OEM_PERIOD,	L"ă" },
					Соответствие {	true,	false,	false,	VK_OEM_PERIOD,	L"Ă" },

					Соответствие {	false,	false,	false,	VK_OEM_2,		L"," },
					Соответствие {	true,	false,	false,	VK_OEM_2,		L"." },

					Соответствие {	false,	false,	false,	VK_SPACE,		L" " },
					Соответствие {	true,	false,	false,	VK_SPACE,		L" " },

					Соответствие {	false,	false,	false,	VK_DECIMAL,		L"." },

				}
			}
		};





	}
}
