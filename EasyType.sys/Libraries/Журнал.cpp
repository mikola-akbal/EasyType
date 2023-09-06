#ifndef Ntddk_H

	#define Ntddk_H

	#include <ntddk.h>

#endif




#ifndef Wdf_H

	#define Wdf_H

	#include <wdf.h>

#endif




#include "Generic.h"




namespace
Журнал
{
	proc
	Сообщение(readonly uni_16_le * readonly Сообщение)
	{
		UNREFERENCED_PARAMETER(Сообщение);
	}
}
