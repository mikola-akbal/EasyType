namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"




#include "..\Коммуникация\Коммуникация.h"




namespace Сокет_EasyType
{
	proc
	Сокет()
	{

	}




	static
	proc
	Отправить_Сообщение
	(
		readonly byte * readonly Буфер,
		readonly uint32 Длина
	)
	{

	}
}
