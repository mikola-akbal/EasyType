#pragma once




#include "Generic.h"




namespace
Журнал
{
	/// <summary>
	/// Файл Журнала
	/// </summary>
	namespace
	Файл
	{
		/// <summary>
		/// Формирует и возвращает путь файла журнала.
		/// 
		/// Этот буфер нужно освободить.
		/// </summary>
		/// 
		/// <returns>
		/// Указатель, который гарантированно не равен null
		/// </returns>
		uni_16_le *
		Сформировать_Путь();
	}
}
