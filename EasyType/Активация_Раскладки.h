#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Активация раскладки.
/// Обработка события активации раскладки тем или иным потоком.
/// </summary>
namespace Активация_Раскладки
{
	/// <summary>
	/// Инициализирует активацию раскладки
	/// </summary>
	bool Инициализировать();




	/// <summary>
	/// Освобождает активацию раскладки
	/// </summary>
	/// <returns></returns>
	proc Освободить();




	/// <summary>
	/// Обработчик события активации раскладки тем или иным потоком
	/// </summary>
	proc Произошла(DWORD Id_Потока);
}
