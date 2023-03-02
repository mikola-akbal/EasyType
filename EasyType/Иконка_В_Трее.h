#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Иконка в трее
/// </summary>
namespace Иконка_В_Трее
{
	/// <summary>
	/// Создаёт иконку в трее, если она ещё не создана
	/// </summary>
	bool Создать();




	/// <summary>
	/// Освобождает иконку в трее, если она есть
	/// </summary>
	proc Освободить();




	/// <summary>
	/// Устанавливает иконку, соответствующую раскладке клавиатуры
	/// </summary>
	proc Установить(HKL Раскладка_Клавиатуры);
}
