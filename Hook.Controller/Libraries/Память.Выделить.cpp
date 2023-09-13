#include "Память.h"




namespace
Память
{
	generic *
	Выделить(readonly uint Длина_В_Байтах)
	{
		return
		Выделить_С_Выравниванием
		(
			Длина_В_Байтах,		// readonly uint Длина_В_Байтах
			1					// readonly uint Выравнивание_В_Байтах
		);
	}
}
