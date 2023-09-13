#include "Строка.h"




namespace
Строка
{
	namespace
	Ascii_8
	{
		bool
		Различаются
		(
			readonly ascii8 * readonly Строка_0,
			readonly ascii8 * readonly Строка_1
		)
		{
			return
			not
			Одинаковые
			(
				Строка_0,
				Строка_1
			);
		}
	}
}
