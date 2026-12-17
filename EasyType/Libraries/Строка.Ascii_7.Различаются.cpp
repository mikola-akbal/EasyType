#include "Строка.h"




namespace
Строка
{
	namespace
	Ascii_7
	{
		bool
		Различаются
		(
			readonly ascii7 * readonly Строка_0,
			readonly ascii7 * readonly Строка_1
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
