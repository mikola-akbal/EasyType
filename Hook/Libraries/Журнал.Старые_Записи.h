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
		Удалить_Если_Файл_Слишком_Большой(readonly ::Файл::Описатель Описатель);
	}
}
