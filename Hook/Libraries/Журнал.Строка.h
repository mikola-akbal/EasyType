#pragma once




#include "Generic.h"




namespace
Журнал
{
	/// <summary>
	/// Строка
	/// </summary>
	class
	Строка
	{
		/// <summary>
		/// Кодировка строки
		/// </summary>
		public:
		readonly
		uint8
		Кодировка =
		0;




		/// <summary>
		/// Указатель на строку в указанной кодировке
		/// </summary>
		public:
		readonly
		generic *
		readonly
		Указатель =
		null;
	};
}
