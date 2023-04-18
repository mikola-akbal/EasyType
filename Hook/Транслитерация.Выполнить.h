#pragma once

#include "framework.h"

#include "units\generic.h"

#include "Раскладки.h"




/// <summary>
/// Транслитерация
/// </summary>
namespace Транслитерация
{
	/// <summary>
	/// Производит транслитерацию из исходной раскладки в целевую
	/// </summary>
	proc Выполнить(::Раскладки::Раскладка * Целевая_Раскладка);
}
