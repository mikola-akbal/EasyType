#pragma once




#include "Generic.h"




namespace
Журнал
{
	/// <summary>
	/// Старые записи
	/// </summary>
	namespace
	Старые_Записи
	{
		/// <summary>
		/// Если файл журнала стал слишком большой, удаляет старые записи
		/// </summary>
		proc
		Если_Файл_Слишком_Большой_Удалить(readonly uni_16_le * readonly Путь_Файла);
	}
}
