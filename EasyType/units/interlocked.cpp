#include "generic.h"




namespace Windows
{
	#include "targetver.h"
	#include <windows.h>
}




/*

	LONG

	A 32-bit signed integer. The range is -2147483648 through 2147483647 decimal.

	This type is declared in WinNT.h as follows:

	typedef long LONG;

*/




int32
interlocked_increment_int32(int32 * variable)
{
	Windows::LONG Результат = Windows::InterlockedAdd
	(
		(Windows::LONG *)variable,	// [in, out] LONG volatile * Addend,
		1							// [in] LONG Value
	);

	return Результат;
}




int32
interlocked_decrement_int32(int32 * variable)
{
	Windows::LONG Результат = Windows::InterlockedAdd
	(
		(Windows::LONG *)variable,	// [in, out] LONG volatile * Addend,
		(-1)						// [in] LONG Value
	);

	return Результат;
}




int32
interlocked_add_int32(int32 * variable, const int32 value)
{
	Windows::LONG Результат = Windows::InterlockedAdd
	(
		(Windows::LONG *)variable,	// [in, out] LONG volatile * Addend,
		value						// [in] LONG Value
	);

	return Результат;
}
