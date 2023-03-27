#pragma once

#include "framework.h"

#include "units\generic.h"




/// <summary>
/// Иконка раскладки
/// </summary>
namespace Иконка_Раскладки
{
	/// <summary>
	/// Получает и возвращает иконку раскладки для указанного основного языка и подъязыка
	/// </summary>
	HICON Получить(uint8 Id_Основного_Языка, uint8 Id_Подъязыка);




	/// <summary>
	/// Возвращает иконку неизвестной раскладки
	/// </summary>
	HICON Неизвестная();
}
