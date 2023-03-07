#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Раскладка потока.
/// 
/// Обновление состояния EasyType (хуки, иконка) в соотвествии с раскладкой указанного потока.
/// </summary>
namespace Раскладка_Потока
{
	/// <summary>
	/// Инициализирует раскладку потока
	/// </summary>
	bool Инициализировать();




	/// <summary>
	/// Освобождает раскладку потока
	/// </summary>
	/// <returns></returns>
	proc Освободить();




	/// <summary>
	/// Обновляет состояние EasyType (хуки, иконка) в соответствии с указанным потоком
	/// </summary>
	proc Обновить_Состояние_EasyType(DWORD Id_Потока);
}
