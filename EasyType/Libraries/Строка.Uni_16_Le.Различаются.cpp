#include "Строка.h"




namespace
Строка
{
	namespace
	Uni_16_Le
	{
		bool
		Различаются
		(
			readonly uni_16_le * readonly Строка_0,
			readonly uni_16_le * readonly Строка_1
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
