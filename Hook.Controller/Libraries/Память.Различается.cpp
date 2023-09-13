#include "Память.h"




namespace
Память
{
	bool
	Различается
	(
		readonly generic * readonly Память_0,
		readonly generic * readonly Память_1,
		readonly uint Длина
	)
	{
		return
		not
		Одинаковая
		(
			Память_0,		// readonly generic * readonly Память_0
			Память_1,		// readonly generic * readonly Память_1
			Длина			// readonly uint Длина
		);
	}
}
