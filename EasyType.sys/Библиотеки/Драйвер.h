#pragma once




#ifndef Ntddk_H

	#define Ntddk_H

	#include <ntddk.h>

#endif




#include "Generic.h"




/// <summary>
/// Драйвер
/// </summary>
class
Драйвер
{
	/// <summary>
	/// Указатель на объект драйвера
	/// </summary>
	public:
	PDRIVER_OBJECT
	Объект =
	null;




	/// <summary>
	/// 
	/// </summary>
	public:
	PUNICODE_STRING
	RegistryPath;
};
