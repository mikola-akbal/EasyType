#pragma once




#include "Generic.h"
#include "Журнал.Строка.h"




namespace
Журнал
{
	/// <summary>
	/// Строки
	/// </summary>
	class
	Строки
	{
		/// <summary>
		/// Количество строк
		/// </summary>
		public:
		readonly
		uint
		Количество =
		0;




		/// <summary>
		/// Указатель на массив строк
		/// </summary>
		public:
		readonly
		Журнал::Строка *
		readonly
		Указатель_На_Массив_Строк =
		null;
	};
}
