#pragma once




#include ".\Units\Generic.h"




#include ".\Раскладки.h"




/// <summary>
/// Транслитерация
/// </summary>
namespace Транслитерация
{
	/// <summary>
	/// Производит транслитерацию из текущей раскладки в целевую
	/// </summary>
	proc Выполнить(readonly ::Раскладки::Раскладка * readonly Целевая_Раскладка);
}
