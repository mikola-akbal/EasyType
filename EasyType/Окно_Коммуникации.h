#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Окно коммуникации
/// </summary>
namespace Окно_Коммуникации
{
	/// <summary>
	/// Создаёт окно коммуникации
	/// </summary>
	bool Создать();




	/// <summary>
	/// Закрывает окно коммуникации
	/// </summary>
	proc Закрыть();




	/// <summary>
	/// Описатель окна коммуникации
	/// </summary>
	extern HWND Описатель;
}
