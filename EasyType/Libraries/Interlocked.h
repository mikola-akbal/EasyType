#pragma once




#include "Generic.h"




/// <summary>
/// Interlocked
/// </summary>
namespace
Interlocked
{
	/// <summary>
	/// Interlocked-инкремент переменной int16
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int16
	Инкремент(int16 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной uint16
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	uint16
	Инкремент(uint16 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int32
	Инкремент(int32 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	uint32
	Инкремент(uint32 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int64
	Инкремент(int64 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	uint64
	Инкремент(uint64 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной int16
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int16
	Декремент(int16 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной uint16
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	uint16
	Декремент(uint16 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int32
	Декремент(int32 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	uint32
	Декремент(uint32 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int64
	Декремент(int64 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	uint64
	Декремент(uint64 volatile * readonly Переменная);




	/// <summary>
	/// Interlocked-добавление к переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	int32
	Добавить
	(
		int32 volatile * readonly Переменная,
		readonly int32 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	uint32
	Добавить
	(
		uint32 volatile * readonly Переменная,
		readonly uint32 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	int64
	Добавить
	(
		int64 volatile * readonly Переменная,
		readonly int64 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	uint64
	Добавить
	(
		uint64 volatile * readonly Переменная,
		readonly uint64 Добавить
	);




	/// <summary>
	/// Interlocked-обмен с переменной int8
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	int8
	Обмен
	(
		int8 volatile * readonly Переменная,
		readonly int8 Обмен
	);




	/// <summary>
	/// Interlocked-обмен с переменной uint8
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	uint8
	Обмен
	(
		uint8 volatile * readonly Переменная,
		readonly uint8 Обмен
	);




	/// <summary>
	/// Interlocked-обмен с переменной int16
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	int16
	Обмен
	(
		int16 volatile * readonly Переменная,
		readonly int16 Обмен
	);




	/// <summary>
	/// Interlocked-обмен с переменной uint16
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	uint16
	Обмен
	(
		uint16 volatile * readonly Переменная,
		readonly uint16 Обмен
	);




	/// <summary>
	/// Interlocked-обмен с переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	int32
	Обмен
	(
		int32 volatile * readonly Переменная,
		readonly int32 Обмен
	);




	/// <summary>
	/// Interlocked-обмен с переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Начальное значение переменной
	/// </returns>
	uint32
	Обмен
	(
		uint32 volatile * readonly Переменная,
		readonly uint32 Обмен
	);




	#if defined(_M_AMD64)

		/// <summary>
		/// Interlocked-обмен с переменной int64
		/// </summary>
		/// 
		/// <returns>
		/// Начальное значение переменной
		/// </returns>
		int64
		Обмен
		(
			int64 volatile * readonly Переменная,
			readonly int64 Обмен
		);




		/// <summary>
		/// Interlocked-обмен с переменной uint64
		/// </summary>
		/// 
		/// <returns>
		/// Начальное значение переменной
		/// </returns>
		uint64
		Обмен
		(
			uint64 volatile * readonly Переменная,
			readonly uint64 Обмен
		);

	#endif

}
