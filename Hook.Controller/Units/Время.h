#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Время
/// </summary>
namespace Время
{
	/// <summary>
	/// Исключение времени
	/// </summary>
	class Исключение_Времени : public Исключение
	{
		public: Исключение_Времени() : Исключение()
		{
			Имя_Типа = L"Исключение_Времени";
		}
	};




	/// <summary>
	/// Поля времени
	/// </summary>
	class Поля_Времени
	{
		/// <summary>
		/// Год.
		/// 
		/// 1601 ... 30827.
		/// </summary>
		public: uint16 Год;




		/// <summary>
		/// Месяц.
		/// 
		/// 1 ... 12.
		/// </summary>
		public: uint16 Месяц;




		/// <summary>
		/// День недели.
		/// 
		/// 0 (воскресенье) ... 6 (суббота).
		/// </summary>
		public: uint16 День_Недели;




		/// <summary>
		/// День.
		/// 
		/// 1 ... 31.
		/// </summary>
		public: uint16 День;




		/// <summary>
		/// Час.
		/// 
		/// 0 ... 23.
		/// </summary>
		public: uint16 Час;




		/// <summary>
		/// Минута.
		/// 
		/// 0 ... 59.
		/// </summary>
		public: uint16 Минута;




		/// <summary>
		/// Секунда.
		/// 
		/// 0 ... 59.
		/// </summary>
		public: uint16 Секунда;




		/// <summary>
		/// Миллисекунда.
		/// 
		/// 0 ... 999.
		/// </summary>
		public: uint16 Миллисекунда;
	};




	/// <summary>
	/// Заполняет Поля_Времени текущим временем UTC.
	/// 
	/// В случае ошибки выбрасывает Исключение_Времени.
	/// </summary>
	proc Текущее_UTC(Поля_Времени * Поля_Времени);




	/// <summary>
	/// Заполняет Поля_Времени текущим локальным временем.
	/// 
	/// В случае ошибки выбрасывает Исключение_Времени.
	/// </summary>
	proc Текущее_Локальное(Поля_Времени * Поля_Времени);




	/// <summary>
	/// Время Unix
	/// </summary>
	namespace Unix
	{
		typedef struct
		{
			/* Generally 0-59, can be 60-61 for leap seconds */
			uint8 second;

			/* 0-59 */
			uint8 minute;

			/* 0-23 */
			uint8 hour;

			/* 1-31 */
			uint8 day;

			/* 1-12 */
			uint8 month;

			/* 1970-3000 */
			uint32 year;
		} Поля_Времени_Unix;




		class Наносекунды
		{
			public: uint64 Секунды;

			public: uint32 Наносекунды;
		};




		class Миллисекунды
		{
			public: uint64 Секунды;

			public: uint32 Миллисекунды;
		};




		/// <summary>
		/// Gives seconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		uint64 Секунды_Utc_С_Начала_Эпохи_Unix();



		/// <summary>
		/// Gives milliseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		proc Миллисекунды_Utc_С_Начала_Эпохи_Unix(Миллисекунды * readonly Миллисекунды);




		/// <summary>
		/// Gives milliseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		uint64 Миллисекунды_Utc_С_Начала_Эпохи_Unix();




		/// <summary>
		/// Gives nanoseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		proc Наносекунды_Utc_С_Начала_Эпохи_Unix(Наносекунды * readonly Наносекунды);




		/// <summary>
		/// Converts seconds since Unix Epoch to local time fields
		/// </summary>
		proc seconds_to_local_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля);




		/// <summary>
		/// Converts seconds since Unix Epoch to Greenwich Mean Time fields
		/// </summary>
		proc seconds_to_greenwich_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля);
	}
}
