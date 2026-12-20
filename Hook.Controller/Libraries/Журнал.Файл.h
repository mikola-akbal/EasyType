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
		/// Возвращает буфер, содержащий полный путь файла журнала.
		/// 
		/// Этот буфер необходимо освободить.
		/// </summary>
		/// 
		/// <returns>
		/// Указатель, который гарантированно не равен null
		/// </returns>
		uni_16_le *
		Путь();
	}
}
