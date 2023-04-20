#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Поток
/// </summary>
namespace Поток
{
	/// <summary>
	/// Исключение потока
	/// </summary>
	class Исключение_Потока : public Исключение
	{
		public: Исключение_Потока() : Исключение()
		{
			Имя_Типа = L"Исключение_Потока";
		}
	};




	/// <summary>
	/// Функция потока
	/// </summary>
	typedef uint32 (*Функция_Потока)(generic * Аргумент);




	/// <summary>
	/// Описатель потока
	/// </summary>
	/// 
	/// <remarks>
	/// WinNT.h:
	/// 
	/// typedef PVOID HANDLE;
	/// </remarks>
	typedef generic * Описатель_Потока;




	/// <summary>
	/// Создаёт поток.
	/// 
	/// В случае ошибки выбрасывает Исключение_Потока.
	/// </summary>
	/// 
	/// <returns>
	/// Описатель потока, который гарантированно не равен null
	/// </returns>
	Описатель_Потока Создать(readonly Функция_Потока Функция_Потока, generic * readonly Аргумент = null);




	/// <summary>
	/// Call it after exiting the thread
	/// </summary>
	proc Освободить(readonly Описатель_Потока Описатель_Потока);




	#if !defined(Бесконечность)
		/* WinBase.h: #define INFINITE 0xFFFFFFFF */
		#define Бесконечность (0xFFFFFFFF)
	#endif




	/// <summary>
	/// Помещает поток в сон на указанное количество миллисекунд
	/// </summary>
	proc Сон(readonly uint32 Миллисекунды);




	/// <summary>
	/// Уступает исполнение другому потоку
	/// </summary>
	proc Уступить_Исполнение();




	/// <summary>
	/// Ожидание завершения потока
	/// </summary>
	/// 
	/// <returns>true - поток завершён. false - таймаут.</returns>
	bool Ожидать_Завершение(readonly Описатель_Потока Описатель_Потока, readonly uint32 Миллисекунды = Бесконечность);




	/*	WinBase:

			#define THREAD_PRIORITY_TIME_CRITICAL    THREAD_BASE_PRIORITY_LOWRT
			#define THREAD_PRIORITY_HIGHEST          THREAD_BASE_PRIORITY_MAX
			#define THREAD_PRIORITY_ABOVE_NORMAL    (THREAD_PRIORITY_HIGHEST-1)
			#define THREAD_PRIORITY_NORMAL           0
			#define THREAD_PRIORITY_BELOW_NORMAL    (THREAD_PRIORITY_LOWEST+1)
			#define THREAD_PRIORITY_LOWEST           THREAD_BASE_PRIORITY_MIN
			#define THREAD_PRIORITY_IDLE             THREAD_BASE_PRIORITY_IDLE

		WinNT.h:

			#define THREAD_BASE_PRIORITY_LOWRT   15
			#define THREAD_BASE_PRIORITY_MAX      2
			#define THREAD_BASE_PRIORITY_MIN    (-2)
			#define THREAD_BASE_PRIORITY_IDLE  (-15)
	*/




	/// <summary>
	/// Приоритет
	/// </summary>
	namespace Приоритет
	{
		readonly int32 Критический_По_Времени = (+ 15);

		readonly int32 Самый_Высокий          = (+  2);

		readonly int32 Выше_Нормального       = (+  1);

		readonly int32 Нормальный             = (   0);

		readonly int32 Ниже_Нормального       = (-  1);

		readonly int32 Самый_Низкий           = (-  2);

		readonly int32 Простаивающий          = (- 15);
	}




	proc Установить_Приоритет(readonly int32 Приоритет);




	/// <summary>
	/// Возвращает Id вызвавшего потока
	/// </summary>
	uint32 Id_Текущего();
}
