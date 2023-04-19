#pragma once




#include ".\Generic.h"




/// <summary>
/// Interlocked
/// </summary>
namespace Interlocked
{
	/// <summary>
	/// Interlocked инкремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int32 Инкремент(int32 * readonly Переменная);




	/// <summary>
	/// Interlocked декремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int32 Декремент(int32 * readonly Переменная);




	/// <summary>
	/// Interlocked добавление к переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	int32 Добавить(int32 * readonly Переменная, readonly int32 Добавить);
}
