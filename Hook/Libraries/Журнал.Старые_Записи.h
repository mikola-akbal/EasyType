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
		/// Удаляет старые записи, если файл журнала стал слишком большой
		/// </summary>
		proc
		Удалить_Если_Файл_Слишком_Большой(readonly ::Файл::Описатель Описатель);
	}
}
