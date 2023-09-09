#pragma once




#include "Libraries\Generic.h"




/// <summary>
/// Состояние EasyType.
/// 
/// Обновление состояния EasyType (битность хуков, иконка)
/// в соответствии с битностью активного процесса и текущей раскладкой.
/// </summary>
namespace Состояние_EasyType
{
	/// <summary>
	/// Обновляет состояние EasyType (битность хуков, иконка)
	/// в соответствии с битностью активного процесса и текущей раскладкой
	/// </summary>
	proc
	Обновить
	(
		readonly uint32 Id_Потока_Ввода,
		readonly uint32 Раскладка_Клавиатуры,
		readonly uint8 Битность
	);
}
