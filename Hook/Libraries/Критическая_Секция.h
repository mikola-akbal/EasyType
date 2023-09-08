#pragma once




namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Критическая секция
/// </summary>
/// 
/// <remarks>
/// Критическая секция может использоваться только потоками одного процесса
/// </remarks>
namespace Критическая_Секция
{
	/// <summary>
	/// Исключение критической секции
	/// </summary>
	class Исключение_Критической_Секции : public Исключение
	{
		public: Исключение_Критической_Секции() : Исключение()
		{
			Имя_Типа = L"Исключение_Критической_Секции";
		}
	};




	/// <summary>
	/// Тело критической секции
	/// </summary>
	typedef
	Фреймворк::CRITICAL_SECTION
	Тело;




	/// <summary>
	/// Инициализирует критическую секцию
	/// </summary>
	/// 
	/// <param name="Критическая_Секция">Указатель на тело критической секции</param>
	/// 
	/// <param name="Количество_Спинов">
	/// Количество спинов.
	/// 
	/// The spin count is useful for critical sections of short duration that can experience high levels of contention.
	/// Contention for the critical section is constant, and each thread makes an expensive call to the WaitForSingleObject function.
	/// If the spin count is set properly, the calling thread does not immediately call WaitForSingleObject when contention occurs.
	/// Instead, the calling thread can acquire ownership of the critical section if it is released during the spin operation.
	/// 
	/// You can improve performance significantly by choosing a small spin count for a critical section of short duration.
	/// The heap manager uses a spin count of roughly 4000 for its per - heap critical sections.
	/// This gives great performance and scalability in almost all worst - case scenarios.
	/// </param>
	proc
	Инициализировать
	(
		Тело * readonly Критическая_Секция,
		readonly uint32 Количество_Спинов = 4000
	);




	/// <summary>
	/// Удаляет критическую секцию
	/// </summary>
	/// 
	/// <param name="Критическая_Секция">Указатель на тело критической секции</param>
	proc
	Удалить(Тело * readonly Критическая_Секция);




	/// <summary>
	/// Занимает критическую секцию
	/// </summary>
	/// 
	/// <param name="Критическая_Секция">Указатель на тело критической секции</param>
	proc
	Занять(Тело * readonly Критическая_Секция);




	/// <summary>
	/// Освобождает критическую секцию
	/// </summary>
	/// 
	/// <param name="Критическая_Секция">Указатель на тело критической секции</param>
	proc
	Освободить(Тело * readonly Критическая_Секция);
}
