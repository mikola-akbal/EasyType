#pragma once




#include ".\Units\Generic.h"




/// <summary>
/// Транслитерация
/// </summary>
namespace Транслитерация
{
	/// <summary>
	/// Раскладки (Транслитерация)
	/// </summary>
	namespace Раскладки
	{
		/// <summary>
		/// Соответствие состояния управляющих клавиш и виртуальной клавиши вводимым символам
		/// </summary>
		struct
		Соответствие
		{
			/// <summary>
			/// Зажата ли клавиша Shift
			/// </summary>
			readonly bool Shift;




			/// <summary>
			/// Зажата ли клавиша Ctrl
			/// </summary>
			readonly bool Ctrl;




			/// <summary>
			/// Зажата ли клавиша Alt
			/// </summary>
			readonly bool Alt;




			/// <summary>
			/// Код виртуальной клавиши
			/// </summary>
			readonly byte Клавиша;




			/// <summary>
			/// Вводимые символы - строка, завершённая null
			/// </summary>
			readonly uni_16_le * readonly Символы;
		};




		/// <summary>
		/// Раскладка (Транслитерация) - соответствие виртуальных клавиш вводимым символам
		/// </summary>
		struct
		Раскладка
		{
			/// <summary>
			/// Id Раскладки
			/// </summary>
			readonly uni_16_le * readonly Id;




			/// <summary>
			/// Количество Соответствий - фактическое количество заполненных Соответствий в массиве
			/// </summary>
			readonly uint32 Количество_Соответствий;




			/// <summary>
			/// Максимальное количество Соответствий - размер массива Соответствий
			/// </summary>
			static readonly uint32 Максимальное_Количество_Соответствий = 105;




			/// <summary>
			/// Массив Соответствий - заполняется только Количество_Соответствий
			/// с индексами от 0 до (Количество_Соответствий - 1)
			/// </summary>
			readonly Соответствие Соответствия[Максимальное_Количество_Соответствий];
		};




		/// <summary>
		/// Количество Раскладок
		/// </summary>
		extern readonly uint32 Количество;




		/// <summary>
		/// Массив Раскладок
		/// </summary>
		extern readonly Раскладка Раскладки[];
	}
}
