#pragma once




namespace
Фреймворк
{
	#ifndef Ntddk_H

		#define Ntddk_H

		#include <ntddk.h>

	#endif
}




#include "Generic.h"




/// <summary>
/// Семафор
/// </summary>
namespace
Семафор
{
	/// <summary>
	/// Тело Семафора
	/// </summary>
	typedef
	Фреймворк::KSEMAPHORE
	Тело;




	/// <summary>
	/// Инициализирует Семафор
	/// </summary>
	/// 
	/// <remarks>
	/// IRQL: PASSIVE_LEVEL
	/// <remarks>
	proc
	Инициализировать(Тело * readonly Семафор);
}
