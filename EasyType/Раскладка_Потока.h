#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Раскладка потока.
/// Обновление состояния EasyType (иконка) в соотвествии с раскладкой указанного потока.
/// </summary>
namespace Раскладка_Потока
{
	/// <summary>
	/// Обновляет состояние EasyType (иконка) в соответствии с указанным потоком
	/// </summary>
	proc Обновить_Состояние_EasyType(DWORD Id_Потока);
}
