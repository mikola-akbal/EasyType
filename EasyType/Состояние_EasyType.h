#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Состояние EasyType.
/// 
/// Обновление состояния EasyType (битность хуков, иконка)
/// в соответствии с битностью активного процесса и текущей раскладкой.
/// </summary>
namespace Состояние_EasyType
{
	/// <summary>
	/// Инициализирует Состояние EasyType
	/// </summary>
	bool Инициализировать();




	/// <summary>
	/// Освобождает Состояние EasyType
	/// </summary>
	/// <returns></returns>
	proc Освободить();




	/// <summary>
	/// Обновляет состояние EasyType (битность хуков, иконка)
	/// в соответствии с битностью активного процесса и текущей раскладкой
	/// </summary>
	proc Обновить(DWORD Id_Потока_Ввода);
}
