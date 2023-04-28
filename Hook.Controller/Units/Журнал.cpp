namespace Framework
{
	#define _CRT_SECURE_NO_WARNINGS

	#define _CRT_NON_CONFORMING_SWPRINTFS




	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Errno_H

		#define Errno_H

		#include <errno.h>

	#endif




	#ifndef Stdio_H

		#define Stdio_H

		#include <stdio.h>

	#endif




	#ifndef Winsock2_H

		#define Winsock2_H

		#pragma comment(lib, "Ws2_32.lib")

		#include <winsock2.h>

	#endif




	#ifndef Commdlg_H

		#define Commdlg_H

		#include <commdlg.h>

	#endif
}




#include "Generic.h"
#include "Время.h"
#include "Строка.h"
#include "Файл.h"
#include "Байтовый_Замок.h"
#include "Критическая_Секция.h"
#include "Файл_Процесса.h"
#include "Поток.h"
#include "Журнал.h"
#include "Исключение.h"
#include "Память.h"




namespace Журнал
{
	/// <summary>
	/// Максимальная длина файла журнала в байтах
	/// </summary>
	static
	readonly
	uint64
	Максимальная_Длина_Файла = 1024 * 1024;




	/// <summary>
	/// Маркер кодировки UTF-8
	/// </summary>
	namespace Маркер_Кодировки_Uni_8
	{
		/// <summary>
		/// Записывает в начало файла маркер кодировки UTF-8
		/// </summary>
		static
		proc
		Записать(readonly Файл::Описатель_Файла Описатель_Файла)
		{
			Файл::Установить_Позицию
			(
				Описатель_Файла,						// readonly Описатель_Файла Описатель_Файла
				Файл::Отсчёт_Смещения::От_Начала,		// readonly uint32 Отсчёт_Смещения
				0										// readonly int64 Смещение
			);




			readonly
			byte
			Маркер_Кодировки_Uni_8[3] =
			{ 0xEF, 0xBB, 0xBF };




			Файл::Записать
			(
				Описатель_Файла,					// readonly Описатель_Файла Описатель_Файла
				Маркер_Кодировки_Uni_8,				// readonly byte * readonly Буфер
				length(Маркер_Кодировки_Uni_8)		// readonly uint32 Длина
			);
		}




		/// <summary>
		/// Записывает в начало файла маркер кодировки UTF-8
		/// </summary>
		static
		proc
		Записать(readonly uni_16_le * readonly Путь_Файла)
		{
			Файл::Описатель_Файла Описатель_Файла = null;




			#define Закрыть_Файл()						\
				if (Описатель_Файла != null)			\
				{										\
					Файл::Закрыть						\
					(									\
						Описатель_Файла					\
					);									\
				}										\




			try
			{
				Описатель_Файла = Файл::Открыть
				(
					Путь_Файла,							// readonly uni_16_le * readonly Путь
					Файл::Доступ::Запись,				// readonly uint32 Доступ
					Файл::Совместный_Доступ::Чтение		// readonly uint32 Разделение_Доступа
				);




				Маркер_Кодировки_Uni_8::Записать(Описатель_Файла);
			}
			catch (...)
			{
				Закрыть_Файл();

				throw;
			}




			Закрыть_Файл();
		}




		static
		proc
		Если_Файл_Пустой_Записать(readonly uni_16_le * readonly Путь_Файла)
		{
			uint64 Длина_Файла;

			try
			{
				Длина_Файла = Файл::Получить_Длину(Путь_Файла);
			}
			catch (readonly Файл::Файл_Не_Существует &)
			{
				Длина_Файла = 0;
			}




			bool Поместить_Маркер_Кодировки = false;

			if (Длина_Файла == 0)
			{
				Поместить_Маркер_Кодировки = true;
			}




			if (Поместить_Маркер_Кодировки == true)
			{
				Маркер_Кодировки_Uni_8::Записать(Путь_Файла);
			}
		}
	}




	/// <summary>
	/// Старые записи
	/// </summary>
	namespace Старые_Записи
	{
		/// <summary>
		/// Находит и возвращает указатель на первый байт символа UTF-8.
		/// 
		/// Начинает с начала буфера и проходит до его конца.
		/// 
		/// Возвращаемый указатель находится в пределах буфера.
		/// 
		/// Если первый байт символа UTF-8 не найден, выбрасывает Исключение.
		/// </summary>
		static
		readonly
		byte *
		Найти_Границу_Символа_Uni_8(readonly byte * readonly Буфер_Uni_8, readonly uint32 Длина_В_Байтах)
		{
			for (uint32 Индекс = 0; Индекс < Длина_В_Байтах; Индекс++)
			{
				readonly
				byte *
				readonly
				Указатель = Буфер_Uni_8 + Индекс;




				readonly
				byte
				Байт =
				*Указатель;




				/*
						| Байтов | Значащих бит | Схема                               |
						---------------------------------------------------------------
						|   1    |       7      | 0xxxxxxx                            |
						|   2    |      11      | 110xxxxx 10xxxxxx                   |
						|   3    |      16      | 1110xxxx 10xxxxxx 10xxxxxx          |
						|   4    |      21      | 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx |

				*/




				// Однобайтовый:
				// 
				// 0xxxxxxx
				// 10000000 = 0x80
				// --------
				// 00000000 = 0x00
				if ((Байт & 0x80) == 0x00)
				{
					return Указатель;
				}
				// Первый байт двухбайтового:
				// 
				// 110xxxxx
				// 11100000 = 0xE0
				// --------
				// 11000000 = 0xC0
				else if ((Байт & 0xE0) == 0xC0)
				{
					return Указатель;
				}
				// Первый байт трёхбайтового:
				// 
				// 1110xxxx
				// 11110000 = 0xF0
				// --------
				// 11100000 = 0xE0
				else if ((Байт & 0xF0) == 0xE0)
				{
					return Указатель;
				}
				// Первый байт четырёхбайтового:
				// 
				// 11110xxx
				// 11111000 = 0xF8
				// --------
				// 11110000 = 0xF0
				else if ((Байт & 0xF8) == 0xF0)
				{
					return Указатель;
				}
			}




			Исключение Исключение;

			Исключение.Сообщение = L"Первый байт символа UTF-8 не найден";

			Исключение.Параметры_Указатели[0] = Буфер_Uni_8;

			Исключение.Параметры_Uint64[0] = Длина_В_Байтах;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		/// <summary>
		/// Удаляет старые записи
		/// </summary>
		static
		proc
		Удалить(readonly uni_16_le * readonly Путь_Файла)
		{
			Файл::Описатель_Файла Описатель_Файла = null;

			byte * Буфер = null;




			#define Освободить_Ресурсы()						\
				if (Описатель_Файла != null)					\
				{												\
					Файл::Закрыть								\
					(											\
						Описатель_Файла							\
					);											\
				}												\
																\
				if (Буфер != null)								\
				{												\
					Память::Освободить							\
					(											\
						Буфер									\
					);											\
				}												\




			try
			{
				Описатель_Файла = Файл::Открыть
				(
					Путь_Файла,											// readonly uni_16_le * readonly Путь
					Файл::Доступ::Чтение | Файл::Доступ::Запись,		// readonly uint32 Доступ
					Файл::Совместный_Доступ::Чтение						// readonly uint32 Разделение_Доступа
				);




				readonly
				uint64
				Длина_Файла =
				Файл::Получить_Длину(Описатель_Файла);

				// Длина проверяется и в использующем коде, но лучше сделать и здесь

				if (Длина_Файла > Максимальная_Длина_Файла)
				{
					// Оставляем половину журнала

					readonly
					uint32
					Длина_Буфера_В_Байтах =
					(uint)(Максимальная_Длина_Файла / 2);




					Буфер = (byte *)Память::Выделить(Длина_Буфера_В_Байтах);




					Файл::Установить_Позицию
					(
						Описатель_Файла,								// readonly Описатель_Файла Описатель_Файла
						Файл::Отсчёт_Смещения::От_Конца,				// readonly uint32 Отсчёт_Смещения
						(-1) * (int64)(int32)Длина_Буфера_В_Байтах		// readonly int64 Смещение
					);




					readonly
					uint32
					Прочитано_Байт =
					Файл::Прочитать
					(
						Описатель_Файла,			// Описатель_Файла
						Буфер,						// byte * readonly Буфер
						Длина_Буфера_В_Байтах		// readonly uint32 Длина
					);

					if (Прочитано_Байт > Длина_Буфера_В_Байтах)
					{
						Исключение Исключение;

						Исключение.Сообщение = L"Прочитано_Байт > Длина_Буфера_В_Байтах";

						Исключение.GetLastError = Framework::GetLastError();

						Исключение.Параметры_Uint[0] = Прочитано_Байт;

						Исключение.Параметры_Uint64[0] = Длина_Буфера_В_Байтах;

						Исключение.Параметры_Указатели[0] = Описатель_Файла;

						Исключение.Файл = __FILEW__;

						Исключение.Номер_Строки = __LINE__;

						throw Исключение;
					}




					readonly
					byte *
					readonly
					Указатель_На_Границу_Символа_Uni_8 =
					Найти_Границу_Символа_Uni_8
					(
						Буфер,						// readonly byte * readonly Буфер_Uni_8
						Длина_Буфера_В_Байтах		// readonly uint Длина_В_Байтах
					);




					readonly
					uint32
					Количество_Байт_Для_Записи =
					Прочитано_Байт - (uint32)(Указатель_На_Границу_Символа_Uni_8 - Буфер);




					Файл::Установить_Длину
					(
						Описатель_Файла,	// readonly Описатель_Файла Описатель_Файла
						0					// readonly uint64 Длина
					);




					Маркер_Кодировки_Uni_8::Записать(Описатель_Файла);




					Файл::Записать
					(
						Описатель_Файла,						// readonly Описатель_Файла Описатель_Файла
						Указатель_На_Границу_Символа_Uni_8,		// readonly byte * readonly Буфер
						Количество_Байт_Для_Записи				// readonly uint32 Длина
					);
				}
			}
			catch (...)
			{
				Освободить_Ресурсы();

				throw;
			}




			Освободить_Ресурсы();
		}




		/// <summary>
		/// Если файл журнала стал слишком большой, удаляет старые записи
		/// </summary>
		static
		proc
		Если_Файл_Слишком_Большой_Удалить(readonly uni_16_le * readonly Путь_Файла)
		{
			uint64 Длина_Файла;

			try
			{
				Длина_Файла = Файл::Получить_Длину(Путь_Файла);
			}
			catch (readonly Файл::Файл_Не_Существует &)
			{
				Длина_Файла = 0;
			}




			if (Длина_Файла > Максимальная_Длина_Файла)
			{
				Старые_Записи::Удалить(Путь_Файла);
			}
		}
	}




	/// <summary>
	/// Формирует и возвращает путь файла журнала.
	/// 
	/// Этот буфер нужно освободить.
	/// </summary>
	/// 
	/// <returns>
	/// Указатель, который гарантированно не равен null
	/// </returns>
	static
	uni_16_le *
	Сформировать_Путь_Файла()
	{
		uni_16_le * Буфер = null;




		#define Освободить_Буфер()				\
			if (Буфер != null)					\
			{									\
				Память::Освободить(Буфер);		\
			}									\




		try
		{
			readonly
			uni_16_le *
			readonly
			Постфикс =
			L".journal.txt";




			readonly
			uint
			Длина_Постфикса_В_Символах =
			::Строка::Uni_16_Le::Длина_В_Символах(Постфикс);




			readonly
			uni_16_le *
			readonly
			Путь_Файла_Процесса =
			Файл_Процесса::Путь();




			readonly
			uint
			Длина_Пути_Файла_Процесса_В_Символах =
			::Строка::Uni_16_Le::Длина_В_Символах(Путь_Файла_Процесса);




			readonly
			uint
			Длина_Пути_Файла_Журнала_В_Символах =
			Длина_Пути_Файла_Процесса_В_Символах + Длина_Постфикса_В_Символах;




			readonly
			uint
			Длина_Буфера_В_Символах =
			Длина_Пути_Файла_Журнала_В_Символах + 1;




			uni_16_le * Буфер = (uni_16_le *)Память::Выделить(Длина_Буфера_В_Символах * length(uni_16_le));




			Буфер[0] = 0;

			::Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				Путь_Файла_Процесса			// readonly uni_16_le * readonly Добавить_В_Конец
			);

			::Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				Постфикс					// readonly uni_16_le * readonly Добавить_В_Конец
			);




			return Буфер;
		}
		catch (...)
		{
			Освободить_Буфер();

			throw;
		}
	}




	/// <summary>
	/// Строка
	/// </summary>
	class Строка
	{
		/// <summary>
		/// Кодировка строки
		/// </summary>
		public:
		readonly
		uint8
		Кодировка;




		/// <summary>
		/// Указатель на строку в указанной кодировке
		/// </summary>
		public:
		readonly
		generic *
		readonly
		Указатель;
	};




	/// <summary>
	/// Строки
	/// </summary>
	class Строки
	{
		/// <summary>
		/// Количество строк
		/// </summary>
		public:
		readonly
		uint
		Количество;




		/// <summary>
		/// Указатель на массив строк
		/// </summary>
		public:
		readonly
		Журнал::Строка *
		readonly
		Указатель_На_Массив_Строк;
	};




	static
	proc
	Записать_Префикс_С_Временем_И_Id_Потока(readonly Файл::Описатель_Файла Описатель_Файла)
	{
		Время::Поля_Времени Поля_Времени;

		Время::Текущее_Локальное(&Поля_Времени);




		readonly
		uint32
		Id_Потока =
		Поток::Id_Текущего();




		readonly uint32 Длина_Буфера_В_Байтах = 1000;

		ascii8 Буфер[Длина_Буфера_В_Байтах];




		Framework::snprintf
		(
			Буфер,
			Длина_Буфера_В_Байтах,
			"%04u.%02u.%02u %02u:%02u:%02u.%03u - Thread %u - ",
			Поля_Времени.Год,
			Поля_Времени.Месяц,
			Поля_Времени.День,
			Поля_Времени.Час,
			Поля_Времени.Минута,
			Поля_Времени.Секунда,
			Поля_Времени.Миллисекунда,
			Id_Потока
		);




		// На всякий случай, финализируем конец буфера

		Буфер[Длина_Буфера_В_Байтах - 1] = 0;




		// В буфере должны быть символы с кодами 0x00 - 0x7F,
		// т.е. правильные символы UTF-8

		//Строка::Преобразование::Нормализовать_Ascii_8_В_Uni_8
		//(
		//	(ascii8 *)Буфер		// ascii8 * readonly Строка_Ascii_8
		//);




		Файл::Записать
		(
			Описатель_Файла,													// readonly Описатель_Файла Описатель_Файла
			(readonly byte *)Буфер,												// readonly byte * readonly Буфер
			(uint32)::Строка::Uni_8::Длина_В_Байтах((readonly byte *)Буфер)		// readonly uint32 Длина
		);
	}




	static
	proc
	Запись_При_Занятой_Критической_Секции(readonly Журнал::Строки * readonly Строки)
	{
		uni_16_le * Путь_Файла = null;

		Файл::Описатель_Файла Описатель_Файла = null;




		#undef Освободить_Ресурсы

		#define Освободить_Ресурсы()						\
			if (Путь_Файла != null)							\
			{												\
				Память::Освободить(Путь_Файла);				\
			}												\
															\
			if (Описатель_Файла != null)					\
			{												\
				Файл::Закрыть								\
				(											\
					Описатель_Файла							\
				);											\
			}												\




		try
		{
			Путь_Файла = Сформировать_Путь_Файла();




			Старые_Записи::Если_Файл_Слишком_Большой_Удалить(Путь_Файла);




			Маркер_Кодировки_Uni_8::Если_Файл_Пустой_Записать(Путь_Файла);




			Описатель_Файла = Файл::Открыть
			(
				Путь_Файла,							// readonly uni_16_le * readonly Путь
				Файл::Доступ::Запись,				// readonly uint32 Доступ
				Файл::Совместный_Доступ::Чтение		// readonly uint32 Разделение_Доступа
			);




			Файл::Установить_Позицию
			(
				Описатель_Файла,						// readonly Описатель_Файла Описатель_Файла
				Файл::Отсчёт_Смещения::От_Конца,		// readonly uint32 Отсчёт_Смещения
				0										// readonly int64 Смещение
			);




			Записать_Префикс_С_Временем_И_Id_Потока(Описатель_Файла);




			readonly uint32 Длина_Буфера_В_Байтах = 4 * 1024;

			byte Буфер[Длина_Буфера_В_Байтах];




			for (uint Индекс_Строки = 0; Индекс_Строки < Строки->Количество; Индекс_Строки++)
			{
				readonly
				Журнал::Строка *
				readonly
				Текущая_Строка =
				&Строки->Указатель_На_Массив_Строк[Индекс_Строки];




				if (Текущая_Строка->Кодировка == ::Строка::Кодировка::Ascii_8)
				{
					readonly
					ascii8 *
					readonly
					Строка =
					(readonly ascii8 *)Текущая_Строка->Указатель;




					::Строка::Преобразование::Ascii_8_В_Uni_8
					(
						Строка,						// readonly ascii8 * readonly Входная_Строка_Ascii_8
						Буфер,						// byte * readonly Выходной_Буфер_Uni_8
						Длина_Буфера_В_Байтах		// readonly uint Длина_Выходного_Буфера_В_Байтах
					);




					Файл::Записать
					(
						Описатель_Файла,								// readonly Описатель_Файла Описатель_Файла
						Буфер,											// readonly byte * readonly Буфер
						(uint32)::Строка::Uni_8::Длина_В_Байтах(Буфер)	// readonly uint32 Длина
					);
				}
				else if (Текущая_Строка->Кодировка == ::Строка::Кодировка::Uni_16_Le)
				{
					readonly
					uni_16_le *
					readonly
					Строка =
					(readonly uni_16_le *)Текущая_Строка->Указатель;




					::Строка::Преобразование::Uni_16_Le_В_Uni_8
					(
						Строка,						// readonly uni_16_le * readonly Входная_Строка_Uni_16_Le
						Буфер,						// byte * readonly Выходной_Буфер_Uni_8
						Длина_Буфера_В_Байтах		// readonly uint Длина_Выходного_Буфера_В_Байтах
					);




					Файл::Записать
					(
						Описатель_Файла,								// readonly Описатель_Файла Описатель_Файла
						Буфер,											// readonly byte * readonly Буфер
						(uint32)::Строка::Uni_8::Длина_В_Байтах(Буфер)	// readonly uint32 Длина
					);
				}
				else
				{
					readonly
					uni_16_le *
					readonly
					Неизвестная_Кодировка =
					L"Запись строки в указанной кодировке не реализована";




					::Строка::Преобразование::Uni_16_Le_В_Uni_8
					(
						Неизвестная_Кодировка,		// readonly uni_16_le * readonly Входная_Строка_Uni_16_Le
						Буфер,						// byte * readonly Выходной_Буфер_Uni_8
						Длина_Буфера_В_Байтах		// readonly uint Длина_Выходного_Буфера_В_Байтах
					);




					Файл::Записать
					(
						Описатель_Файла,								// readonly Описатель_Файла Описатель_Файла
						Буфер,											// readonly byte * readonly Буфер
						(uint32)::Строка::Uni_8::Длина_В_Байтах(Буфер)	// readonly uint32 Длина
					);
				}
			}




			readonly
			ascii8 *
			readonly
			Новая_Строка =
			"\r\n";




			::Строка::Преобразование::Ascii_8_В_Uni_8
			(
				Новая_Строка,				// readonly ascii8 * readonly Входная_Строка_Ascii_8
				Буфер,						// byte * readonly Выходной_Буфер_Uni_8
				Длина_Буфера_В_Байтах		// readonly uint Длина_Выходного_Буфера_В_Байтах
			);




			Файл::Записать
			(
				Описатель_Файла,								// readonly Описатель_Файла Описатель_Файла
				Буфер,											// readonly byte * readonly Буфер
				(uint32)::Строка::Uni_8::Длина_В_Байтах(Буфер)	// readonly uint32 Длина
			);
		}
		catch (...)
		{
			Освободить_Ресурсы();

			throw;
		}




		Освободить_Ресурсы();
	}




	/// <summary>
	/// Критическая секция, обеспечивающая запись в файл только одним потоком
	/// </summary>
	static
	::Критическая_Секция::Тело
	Критическая_Секция;




	static
	proc
	Инициализировать_Критическую_Секцию()
	{
		::Критическая_Секция::Инициализировать(&Критическая_Секция, 100);
	}




	/// <summary>
	/// Инициализация
	/// </summary>
	namespace Инициализация
	{
		/// <summary>
		/// Байтовый замок инициализации
		/// </summary>
		static
		byte
		Байтовый_Замок =
		::Байтовый_Замок::Свободен;




		/// <summary>
		/// Флаг, показывающий, что инициализация выполнена
		/// </summary>
		static
		bool
		Выполнена = false;




		/// <summary>
		/// Инициализация, которая требуется модулю
		/// </summary>
		static
		proc
		Инициализировать()
		{
			Инициализировать_Критическую_Секцию();
		}




		/// <summary>
		/// Выполняет инициализацию, занимая байтовый замок
		/// </summary>
		static
		proc
		Выполнить()
		{
			Байтовый_Замок::Занять(&Байтовый_Замок);

			try
			{
				if (Выполнена == false)
				{
					Инициализировать();

					Выполнена = true;
				}




				Байтовый_Замок::Освободить(&Байтовый_Замок);
			}
			catch (...)
			{
				Байтовый_Замок::Освободить(&Байтовый_Замок);

				throw;
			}
		}




		/// <summary>
		/// Выполняет инициализацию, если она ещё не сделана
		/// </summary>
		static
		proc
		Выполнить_Если_Не_Сделана()
		{
			if (Выполнена == true)
			{
				return;
			}




			Выполнить();
		}
	}




	/// <summary>
	/// Главная функция, делающая запись.
	/// 
	/// Все остальные функции записывают путём вызова этой функции.
	/// 
	/// Занимает критическую секцию, обеспечивающий запись в файл журнала только одним потоком.
	/// </summary>
	/// 
	/// <param name="Строки">
	/// Строки, конкатенацию которых нужно записать в Журнал
	/// </param>
	static
	proc
	Запись(readonly Журнал::Строки * readonly Строки)
	{
		Инициализация::Выполнить_Если_Не_Сделана();




		::Критическая_Секция::Занять(&Критическая_Секция);




		#define Освободить_Критическую_Секцию() ::Критическая_Секция::Освободить(&Критическая_Секция);




		try
		{
			Запись_При_Занятой_Критической_Секции(Строки);
		}
		catch (...)
		{
			Освободить_Критическую_Секцию();

			throw;
		}




		Освободить_Критическую_Секцию();
	}




	proc
	Запись_Исключение(readonly ::Исключение * readonly Исключение)
	{
		try
		{
			if (Исключение == null)
			{
				Запись(L"Исключение == null - нет возможности записать исключение - так быть не должно");

				return;
			}




			Запись("------------------------------------------------------");




			Запись(L"Исключение:");




			if (Исключение->Имя_Типа != null)
			{
				Запись(L"Имя типа = ", Исключение->Имя_Типа);
			}




			if (Исключение->Сообщение != null)
			{
				Запись(L"Сообщение = ", Исключение->Сообщение);
			}




			for (uint Индекс = 0; Индекс < elemscount(Исключение->Параметры_Указатели); Индекс++)
			{
				readonly generic * readonly Параметр_Указатель = Исключение->Параметры_Указатели[Индекс];

				if (Параметр_Указатель != null)
				{
					Запись_Число_Указатель(L"Параметры_Указатели[", Индекс, L"] = ", Параметр_Указатель);
				}
			}




			for (uint Индекс = 0; Индекс < elemscount(Исключение->Параметры_Uint); Индекс++)
			{
				uint Параметр_Uint = Исключение->Параметры_Uint[Индекс];

				if (Параметр_Uint != 0)
				{
					Запись(L"Параметры_Uint[", Индекс, L"] = ", Параметр_Uint);
				}
			}




			for (uint Индекс = 0; Индекс < elemscount(Исключение->Параметры_Uint64); Индекс++)
			{
				uint64 Параметр_Uint64 = Исключение->Параметры_Uint64[Индекс];

				if (Параметр_Uint64 != 0)
				{
					Запись(L"Параметры_Uint64[", Индекс, L"] = ", Параметр_Uint64);
				}
			}




			for (uint Индекс = 0; Индекс < elemscount(Исключение->Параметры_Uni_16_Le); Индекс++)
			{
				readonly uni_16_le * Параметр_Uni_16_Le = Исключение->Параметры_Uni_16_Le[Индекс];

				if (Параметр_Uni_16_Le != null)
				{
					Запись(L"Параметры_Uni_16_Le[", Индекс, L"] = ", Параметр_Uni_16_Le);
				}
			}




			for (uint Индекс = 0; Индекс < elemscount(Исключение->Параметры_Ascii_8); Индекс++)
			{
				readonly ascii8 * Параметр_Ascii_8 = Исключение->Параметры_Ascii_8[Индекс];

				if (Параметр_Ascii_8 != null)
				{
					Запись("Параметры_Ascii_8[", Индекс, "] = ", Параметр_Ascii_8);
				}
			}




			if (Исключение->GetLastError != 0)
			{
				Запись_GetLastError(Исключение->GetLastError);
			}




			if (Исключение->Errno != 0)
			{
				Запись_Errno(Исключение->Errno);
			}




			if (Исключение->WSAGetLastError != 0)
			{
				Запись_WSAGetLastError(Исключение->WSAGetLastError);
			}




			if (Исключение->Код_Ошибки != 0)
			{
				Запись_Код_И_Описание_Ошибки(Исключение->Код_Ошибки);
			}




			if (Исключение->Файл != null)
			{
				Запись(L"Файл = ", Исключение->Файл);
			}




			if (Исключение->Номер_Строки != 0)
			{
				Запись(L"Номер строки = ", Исключение->Номер_Строки);
			}




			Запись("------------------------------------------------------");
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly ascii8 * readonly Строка)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[1]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	extern "C"
	proc
	journal_record(readonly ascii8 * readonly Строка)
	{
		try
		{
			Запись(Строка);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[2]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_1
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1,
		readonly ascii8 * readonly Строка_2
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[3]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_2
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1,
		readonly ascii8 * readonly Строка_2,
		readonly ascii8 * readonly Строка_3
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[4]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_2
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_3
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly uni_16_le * readonly Строка)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[1]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[2]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_1
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[3]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_2
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[4]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_2
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_3
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[5]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_2
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_3
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_4
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4,
		readonly uni_16_le * readonly Строка_5
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[6]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_0
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_1
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_2
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_3
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_4
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_5
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_Uni_16_Le,
		readonly ascii8 * readonly Строка_Ascii_8
	)
	{
		try
		{
			readonly
			Журнал::Строка
			Массив_Строк[2]
			{
				Журнал::Строка
				{
					::Строка::Кодировка::Uni_16_Le,

					Строка_Uni_16_Le
				},

				Журнал::Строка
				{
					::Строка::Кодировка::Ascii_8,

					Строка_Ascii_8
				}
			};




			readonly
			Журнал::Строки
			Строки
			{
				elemscount(Массив_Строк),

				Массив_Строк
			};




			Запись(&Строки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly ascii8 * readonly Строка, readonly uint64 Число)
	{
		try
		{
			readonly uint Длина_Буфера_В_Байтах = 50;

			ascii8 Буфер[Длина_Буфера_В_Байтах];




			Framework::snprintf
			(
				Буфер,
				Длина_Буфера_В_Байтах,
				"%llu",
				Число
			);

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly uni_16_le * readonly Строка, readonly uint64 Число)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число
			);

			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly uni_16_le * readonly Строка_0, readonly uint64 Число, readonly uni_16_le * readonly Строка_1)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число
			);

			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка_0, Буфер, Строка_1);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly uni_16_le * readonly Строка_0, readonly uint64 Число, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число
			);

			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка_0, Буфер, Строка_1, Строка_2);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly ascii8 * readonly Строка_0, readonly uint64 Число, readonly ascii8 * readonly Строка_1, readonly ascii8 * readonly Строка_2)
	{
		try
		{
			readonly uint Длина_Буфера_В_Байтах = 50;

			ascii8 Буфер[Длина_Буфера_В_Байтах];




			Framework::snprintf
			(
				Буфер,
				Длина_Буфера_В_Байтах,
				"%llu",
				Число
			);

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;




			Запись(Строка_0, Буфер, Строка_1, Строка_2);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись(readonly uni_16_le * readonly Строка_0, readonly uint64 Число_0, readonly uni_16_le * readonly Строка_1, readonly uint64 Число_1)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер_0[Длина_Буфера_В_Символах];

			uni_16_le Буфер_1[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер_0,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число_0
			);

			Буфер_0[Длина_Буфера_В_Символах - 1] = 0;




			Framework::_snwprintf
			(
				Буфер_1,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число_1
			);

			Буфер_1[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка_0, Буфер_0, Строка_1, Буфер_1);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Указатель
	(
		readonly uni_16_le * readonly Строка,
		readonly generic * readonly Указатель
	)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер,
				Длина_Буфера_В_Символах,
				L"0x%llX",
				(uint64)(uint)Указатель
			);

			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Число_Указатель
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly generic * readonly Указатель
	)
	{
		try
		{
			readonly uint Длина_Буфера_В_Символах = 50;

			uni_16_le Буфер_Числа[Длина_Буфера_В_Символах];

			uni_16_le Буфер_Указателя[Длина_Буфера_В_Символах];




			Framework::_snwprintf
			(
				Буфер_Числа,
				Длина_Буфера_В_Символах,
				L"%llu",
				Число
			);

			Буфер_Числа[Длина_Буфера_В_Символах - 1] = 0;




			Framework::_snwprintf
			(
				Буфер_Указателя,
				Длина_Буфера_В_Символах,
				L"0x%llX",
				(uint64)(uint)Указатель
			);

			Буфер_Указателя[Длина_Буфера_В_Символах - 1] = 0;




			Запись(Строка_0, Буфер_Числа, Строка_1, Буфер_Указателя);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Шестнадцатеричное
	(
		readonly ascii8 * readonly Строка,
		readonly uint64 Число
	)
	{
		try
		{
			readonly uint32 Длина_Буфера_В_Байтах = 50;

			ascii8 Буфер[Длина_Буфера_В_Байтах];




			Framework::snprintf
			(
				Буфер,
				Длина_Буфера_В_Байтах,
				"0x%llX",
				Число
			);

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка,
		readonly uint64 Число
	)
	{
		try
		{
			readonly uint32 Длина_Буфера_В_Байтах = 50;

			uni_16_le Буфер[Длина_Буфера_В_Байтах];




			Framework::_snwprintf
			(
				Буфер,
				Длина_Буфера_В_Байтах,
				L"0x%llX",
				Число
			);

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Вещественное
	(
		readonly ascii8 * readonly Строка,
		readonly real64 Число
	)
	{
		try
		{
			readonly uint32 Длина_Буфера_В_Байтах = 100;

			ascii8 Буфер[Длина_Буфера_В_Байтах];




			Framework::snprintf
			(
				Буфер,
				Длина_Буфера_В_Байтах,
				"%.15lf",
				Число
			);

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Память
	(
		readonly ascii8 * readonly Строка,
		readonly byte * readonly Память,
		readonly uint Длина
	)
	{
		try
		{
			readonly uint Длина_Буфера_В_Байтах = 8 * 1024;

			ascii8 Буфер[Длина_Буфера_В_Байтах];




			readonly uint memory_length = less(Длина, (Длина_Буфера_В_Байтах - 1) / 2);

			for (uint Индекс_Байта = 0; Индекс_Байта < memory_length; Индекс_Байта++)
			{
				uint8 low = Память[Индекс_Байта] & 0x0F;

				if (low < 10)
				{
					Буфер[2 * (memory_length - Индекс_Байта) - 1] = 0x30 + low;
				}
				else
				{
					Буфер[2 * (memory_length - Индекс_Байта) - 1] = 0x41 + low - 10;
				}




				uint8 high = Память[Индекс_Байта] >> 4;

				if (high < 10)
				{
					Буфер[2 * (memory_length - Индекс_Байта) - 2] = 0x30 + high;
				}
				else
				{
					Буфер[2 * (memory_length - Индекс_Байта) - 2] = 0x41 + high - 10;
				}
			}

			Буфер[2 * memory_length] = 0;




			Запись(Строка, Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	/// <summary>
	/// Если код Errno известен, возвращает указатель на мнемонику Errno.
	/// Если код Errno не известен, возвращает null.
	/// </summary>
	static
	readonly
	ascii8 *
	Мнемоника_Errno(readonly int Errno)
	{
		branch(Errno)
		{
			equal 1 : return "EPERM";

			equal 2 : return "ENOENT";

			equal 3 : return "ESRCH";

			equal 4 : return "EINTR";

			equal 5 : return "EIO";

			equal 6 : return "ENXIO";

			equal 7 : return "E2BIG";

			equal 8 : return "ENOEXEC";

			equal 9 : return "EBADF";

			equal 10 : return "ECHILD";

			equal 11 : return "EAGAIN";

			equal 12 : return "ENOMEM";

			equal 13 : return "EACCES";

			equal 14 : return "EFAULT";

			equal 16 : return "EBUSY";

			equal 17 : return "EEXIST";

			equal 18 : return "EXDEV";

			equal 19 : return "ENODEV";

			equal 20 : return "ENOTDIR";

			equal 21 : return "EISDIR";

			equal 22 : return "EINVAL";

			equal 23 : return "ENFILE";

			equal 24 : return "EMFILE";

			equal 25 : return "ENOTTY";

			equal 27 : return "EFBIG";

			equal 28 : return "ENOSPC";

			equal 29 : return "ESPIPE";

			equal 30 : return "EROFS";

			equal 31 : return "EMLINK";

			equal 32 : return "EPIPE";

			equal 33 : return "EDOM";

			equal 34 : return "ERANGE";

			equal 36 : return "EDEADLK";

			equal 38 : return "ENAMETOOLONG";

			equal 39 : return "ENOLCK";

			equal 40 : return "ENOSYS";

			equal 41 : return "ENOTEMPTY";

			equal 42 : return "EILSEQ";

			equal 80 : return "STRUNCATE";

			equal 100 : return "EADDRINUSE";

			equal 101 : return "EADDRNOTAVAIL";

			equal 102 : return "EAFNOSUPPORT";

			equal 103 : return "EALREADY";

			equal 104 : return "EBADMSG";

			equal 105 : return "ECANCELED";

			equal 106 : return "ECONNABORTED";

			equal 107 : return "ECONNREFUSED";

			equal 108 : return "ECONNRESET";

			equal 109 : return "EDESTADDRREQ";

			equal 110 : return "EHOSTUNREACH";

			equal 111 : return "EIDRM";

			equal 112 : return "EINPROGRESS";

			equal 113 : return "EISCONN";

			equal 114 : return "ELOOP";

			equal 115 : return "EMSGSIZE";

			equal 116 : return "ENETDOWN";

			equal 117 : return "ENETRESET";

			equal 118 : return "ENETUNREACH";

			equal 119 : return "ENOBUFS";

			equal 120 : return "ENODATA";

			equal 121 : return "ENOLINK";

			equal 122 : return "ENOMSG";

			equal 123 : return "ENOPROTOOPT";

			equal 124 : return "ENOSR";

			equal 125 : return "ENOSTR";

			equal 126 : return "ENOTCONN";

			equal 127 : return "ENOTRECOVERABLE";

			equal 128 : return "ENOTSOCK";

			equal 129 : return "ENOTSUP";

			equal 130 : return "EOPNOTSUPP";

			equal 131 : return "EOTHER";

			equal 132 : return "EOVERFLOW";

			equal 133 : return "EOWNERDEAD";

			equal 134 : return "EPROTO";

			equal 135 : return "EPROTONOSUPPORT";

			equal 136 : return "EPROTOTYPE";

			equal 137 : return "ETIME";

			equal 138 : return "ETIMEDOUT";

			equal 139 : return "ETXTBSY";

			equal 140 : return "EWOULDBLOCK";

			other: return null;
		}
	}




	/// <summary>
	/// Если сообщение Errno известно, возвращает указатель на сообщение Errno.
	/// Если сообщение Errno не известно, возвращает null.
	/// </summary>
	static
	readonly
	ascii8 *
	Сообщение_Errno(readonly int Errno)
	{
		branch(Errno)
		{
			equal 0 : return "No error";

			equal 1 : return "Operation not permitted";

			equal 2 : return "No such file or directory. The specified file or directory doesn't exist or can't be found. This message can occur whenever a specified file doesn't exist or a component of a path doesn't specify an existing directory.";

			equal 3 : return "No such process";

			equal 4 : return "Interrupted function";

			equal 5 : return "Input/output error";

			equal 6 : return "No such device or address";

			equal 7 : return "Argument list too long";

			equal 8 : return "Exec format error. An attempt was made to execute a file that isn't executable or that has an invalid executable-file format.";

			equal 9 : return "Bad file number. There are two possible causes: 1) The specified file descriptor isn't a valid value or doesn't refer to an open file. 2) An attempt was made to write to a file or device opened for read-only access.";

			equal 10 : return "No spawned processes";

			equal 11 : return "No more processes or not enough memory or maximum nesting level reached. An attempt to create a new process failed because there are no more process slots, or there isn't enough memory, or the maximum nesting level has been reached.";

			equal 12 : return "Not enough memory is available for the attempted operator. For example, this message can occur when insufficient memory is available to execute a child process, or when the allocation request in a _getcwd call can't be satisfied.";

			equal 13 : return "Permission denied. The file's permission setting doesn't allow the specified access. An attempt was made to access a file (or, in some cases, a directory) in a way that's incompatible with the file's attributes.\r\n\r\nFor example, the error can occur when an attempt is made to read from a file that isn't open. Or, on an attempt to open an existing read-only file for writing, or to open a directory instead of a file. Under MS-DOS operating system versions 3.0 and later, EACCES may also indicate a locking or sharing violation.\r\n\r\nThe error can also occur in an attempt to rename a file or directory or to remove an existing directory.";

			equal 14 : return "Bad address";

			equal 15 : return "Unknown error";

			equal 16 : return "Device or resource busy";

			equal 17 : return "Files exists. An attempt has been made to create a file that already exists. For example, the _O_CREAT and _O_EXCL flags are specified in an _open call, but the named file already exists.";

			equal 18 : return "Cross-device link. An attempt was made to move a file to a different device (using the rename function).";

			equal 19 : return "No such device";

			equal 20 : return "Not a directory";

			equal 21 : return "Is a directory";

			equal 22 : return "Invalid argument. An invalid value was given for one of the arguments to a function. For example, the value given for the origin when positioning a file pointer (by a call to fseek) is before the beginning of the file.";

			equal 23 : return "Too many files open in system";

			equal 24 : return "Too many open files. No more file descriptors are available, so no more files can be opened.";

			equal 25 : return "Inappropriate I/O control operation";

			equal 26 : return "Unknown error";

			equal 27 : return "File too large";

			equal 28 : return "No space left on device. No more space for writing is available on the device (for example, when the disk is full).";

			equal 29 : return "Invalid seek";

			equal 30 : return "Read only file system";

			equal 31 : return "Too many links";

			equal 32 : return "Broken pipe";

			equal 33 : return "Math argument. The argument to a math function isn't in the domain of the function.";

			equal 34 : return "Result too large. An argument to a math function is too large, resulting in partial or total loss of significance in the result. This error can also occur in other functions when an argument is larger than expected (for example, when the buffer argument to _getcwd is longer than expected).";

			equal 35 : return "Unknown error";

			equal 36 : return "Resource deadlock would occur";

			equal 37 : return "Unknown error";

			equal 38 : return "Filename too long";

			equal 39 : return "No locks available";

			equal 40 : return "Function not supported";

			equal 41 : return "Directory not empty";

			equal 42 : return "Illegal sequence of bytes (for example, in an MBCS string)";

			equal 80 : return "A string copy or concatenation resulted in a truncated string. See _TRUNCATE.";

			// The following values are supported for compatibility with POSIX:

			equal 100 : return "Address in use";

			equal 101 : return "Address not available";

			equal 102 : return "Address family not supported";

			equal 103 : return "Connection already in progress";

			equal 104 : return "Bad message";

			equal 105 : return "Operation canceled";

			equal 106 : return "Connection aborted";

			equal 107 : return "Connection refused";

			equal 108 : return "Connection reset";

			equal 109 : return "Destination address required";

			equal 110 : return "Host unreachable";

			equal 111 : return "Identifier removed";

			equal 112 : return "Operation in progress";

			equal 113 : return "Already connected";

			equal 114 : return "Too many symbolic link levels";

			equal 115 : return "Message size";

			equal 116 : return "Network down";

			equal 117 : return "Network reset";

			equal 118 : return "Network unreachable";

			equal 119 : return "No buffer space";

			equal 120 : return "No message available";

			equal 121 : return "No link";

			equal 122 : return "No message";

			equal 123 : return "No protocol option";

			equal 124 : return "No stream resources";

			equal 125 : return "Not a stream";

			equal 126 : return "Not connected";

			equal 127 : return "State not recoverable";

			equal 128 : return "Not a socket";

			equal 129 : return "Not supported";

			equal 130 : return "Operation not supported";

			equal 131 : return "Other";

			equal 132 : return "Value too large";

			equal 133 : return "Owner dead";

			equal 134 : return "Protocol error";

			equal 135 : return "Protocol not supported";

			equal 136 : return "Wrong protocol type";

			equal 137 : return "Stream timeout";

			equal 138 : return "Timed out";

			equal 139 : return "Text file busy";

			equal 140 : return "Operation would block";

			other: return null;
		}
	}




	proc
	Запись_Errno(readonly int Errno)
	{
		try
		{
			Запись(L"Errno = ", Errno);




			readonly
			ascii8 *
			readonly
			Мнемоника =
			Мнемоника_Errno(Errno);




			if (Мнемоника != null)
			{
				Запись(L"Мнемоника Errno = ", Мнемоника);
			}




			readonly
			uni_16_le *
			readonly
			Системное_Сообщение =
			Framework::_wcserror(Errno);




			bool Использовать_Системное_Сообщение = false;

			if (Системное_Сообщение != null)
			{
				readonly
				uint
				Длина_Системного_Сообщения =
				::Строка::Uni_16_Le::Длина_В_Символах(Системное_Сообщение);

				if (Длина_Системного_Сообщения > 0)
				{
					Использовать_Системное_Сообщение = true;
				}
			}




			if (Использовать_Системное_Сообщение == true)
			{
				// Копируем, потому что строка может быть перезаписана:
				// 
				// ... return a pointer to an error-message string,
				// in a thread-local storage buffer owned by the runtime.
				// Later calls on the same thread can overwrite this string.




				readonly uint Длина_Буфера_В_Символах = 2000;

				uni_16_le Буфер[Длина_Буфера_В_Символах];

				Буфер[0] = 0;




				::Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,							// uni_16_le * readonly Назначение
					Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Символах
					Системное_Сообщение				// readonly uni_16_le * readonly Добавить_В_Конец
				);




				Запись(L"Системное сообщение Errno = ", Буфер);
			}
			// Используем строку сообщения Errno из этого модуля
			else
			{
				readonly
				ascii8 *
				readonly
				Сообщение =
				Сообщение_Errno(Errno);




				if (Сообщение != null)
				{
					Запись(L"Сообщение Errno = ", Сообщение);
				}
			}
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Errno()
	{
		try
		{
			readonly
			int
			Errno =
			*Framework::_errno();




			Запись_Errno(Errno);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Описание_Ошибки(readonly uint32 Код_Ошибки)
	{
		try
		{
			readonly
			uint
			Длина_Буфера_В_Символах = 2000;




			uni_16_le Буфер[Длина_Буфера_В_Символах];




			// MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US)

			readonly
			Framework::DWORD
			Id_Языка =
			(((Framework::WORD)(SUBLANG_ENGLISH_US)) << 10) | (Framework::WORD)(LANG_ENGLISH);




			readonly
			Framework::DWORD
			Результат =
			Framework::FormatMessageW
			(
				FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,		// [in]           DWORD   dwFlags
				null,															// [in, optional] LPCVOID lpSource
				Код_Ошибки,														// [in]           DWORD   dwMessageId
				Id_Языка,														// [in]           DWORD   dwLanguageId
				(Framework::LPWSTR)Буфер,										// [out]          LPWSTR  lpBuffer
				Длина_Буфера_В_Символах,										// [in]           DWORD   nSize
				null															// [in, optional] va_list *Arguments
			);

			if (Результат == 0)
			{
				Запись(L"Запись_Описание_Ошибки() - Ошибка в FormatMessageW() - получить описание ошибки не удалось. Код_Ошибки = ", Код_Ошибки);

				return;
			}




			Буфер[Длина_Буфера_В_Символах - 1] = 0;




			readonly
			uint
			Длина_Сообщения_В_Символах =
			::Строка::Uni_16_Le::Длина_В_Символах(Буфер);

			if (Длина_Сообщения_В_Символах > 2)
			{
				if (Буфер[Длина_Сообщения_В_Символах - 1] == '\n')
				{
					Буфер[Длина_Сообщения_В_Символах - 1] = 0;
				}

				if (Буфер[Длина_Сообщения_В_Символах - 2] == '\r')
				{
					Буфер[Длина_Сообщения_В_Символах - 2] = 0;
				}
			}




			Запись(L"Описание ошибки = ", Буфер);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	/// <summary>
	/// Если код ошибки известен, возвращает указатель на мнемонику ошибки.
	/// Если код ошибки не известен, возвращает null.
	/// </summary>
	static
	readonly
	ascii8 *
	Мнемоника_Ошибки(readonly uint32 Код_Ошибки)
	{
		branch(Код_Ошибки)
		{
			//------------------------------------------------------------------------

			equal 0 : return "ERROR_SUCCESS";

			equal 1 : return "ERROR_INVALID_FUNCTION";

			equal 2 : return "ERROR_FILE_NOT_FOUND";

			equal 3 : return "ERROR_PATH_NOT_FOUND";

			equal 4 : return "ERROR_TOO_MANY_OPEN_FILES";

			equal 5 : return "ERROR_ACCESS_DENIED";

			equal 6 : return "ERROR_INVALID_HANDLE";

			equal 7 : return "ERROR_ARENA_TRASHED";

			equal 8 : return "ERROR_NOT_ENOUGH_MEMORY";

			equal 9 : return "ERROR_INVALID_BLOCK";

			equal 10 : return "ERROR_BAD_ENVIRONMENT";

			equal 11 : return "ERROR_BAD_FORMAT";

			equal 12 : return "ERROR_INVALID_ACCESS";

			equal 13 : return "ERROR_INVALID_DATA";

			equal 14 : return "ERROR_OUTOFMEMORY";

			equal 15 : return "ERROR_INVALID_DRIVE";

			equal 16 : return "ERROR_CURRENT_DIRECTORY";

			equal 17 : return "ERROR_NOT_SAME_DEVICE";

			equal 18 : return "ERROR_NO_MORE_FILES";

			equal 19 : return "ERROR_WRITE_PROTECT";

			equal 20 : return "ERROR_BAD_UNIT";

			equal 21 : return "ERROR_NOT_READY";

			equal 22 : return "ERROR_BAD_COMMAND";

			equal 23 : return "ERROR_CRC";

			equal 24 : return "ERROR_BAD_LENGTH";

			equal 25 : return "ERROR_SEEK";

			equal 26 : return "ERROR_NOT_DOS_DISK";

			equal 27 : return "ERROR_SECTOR_NOT_FOUND";

			equal 28 : return "ERROR_OUT_OF_PAPER";

			equal 29 : return "ERROR_WRITE_FAULT";

			equal 30 : return "ERROR_READ_FAULT";

			equal 31 : return "ERROR_GEN_FAILURE";

			equal 32 : return "ERROR_SHARING_VIOLATION";

			equal 33 : return "ERROR_LOCK_VIOLATION";

			equal 34 : return "ERROR_WRONG_DISK";

			equal 36 : return "ERROR_SHARING_BUFFER_EXCEEDED";

			equal 38 : return "ERROR_HANDLE_EOF";

			equal 39 : return "ERROR_HANDLE_DISK_FULL";

			equal 50 : return "ERROR_NOT_SUPPORTED";

			equal 51 : return "ERROR_REM_NOT_LIST";

			equal 52 : return "ERROR_DUP_NAME";

			equal 53 : return "ERROR_BAD_NETPATH";

			equal 54 : return "ERROR_NETWORK_BUSY";

			equal 55 : return "ERROR_DEV_NOT_EXIST";

			equal 56 : return "ERROR_TOO_MANY_CMDS";

			equal 57 : return "ERROR_ADAP_HDW_ERR";

			equal 58 : return "ERROR_BAD_NET_RESP";

			equal 59 : return "ERROR_UNEXP_NET_ERR";

			equal 60 : return "ERROR_BAD_REM_ADAP";

			equal 61 : return "ERROR_PRINTQ_FULL";

			equal 62 : return "ERROR_NO_SPOOL_SPACE";

			equal 63 : return "ERROR_PRINT_CANCELLED";

			equal 64 : return "ERROR_NETNAME_DELETED";

			equal 65 : return "ERROR_NETWORK_ACCESS_DENIED";

			equal 66 : return "ERROR_BAD_DEV_TYPE";

			equal 67 : return "ERROR_BAD_NET_NAME";

			equal 68 : return "ERROR_TOO_MANY_NAMES";

			equal 69 : return "ERROR_TOO_MANY_SESS";

			equal 70 : return "ERROR_SHARING_PAUSED";

			equal 71 : return "ERROR_REQ_NOT_ACCEP";

			equal 72 : return "ERROR_REDIR_PAUSED";

			equal 80 : return "ERROR_FILE_EXISTS";

			equal 82 : return "ERROR_CANNOT_MAKE";

			equal 83 : return "ERROR_FAIL_I24";

			equal 84 : return "ERROR_OUT_OF_STRUCTURES";

			equal 85 : return "ERROR_ALREADY_ASSIGNED";

			equal 86 : return "ERROR_INVALID_PASSWORD";

			equal 87 : return "ERROR_INVALID_PARAMETER";

			equal 88 : return "ERROR_NET_WRITE_FAULT";

			equal 89 : return "ERROR_NO_PROC_SLOTS";

			equal 100 : return "ERROR_TOO_MANY_SEMAPHORES";

			equal 101 : return "ERROR_EXCL_SEM_ALREADY_OWNED";

			equal 102 : return "ERROR_SEM_IS_SET";

			equal 103 : return "ERROR_TOO_MANY_SEM_REQUESTS";

			equal 104 : return "ERROR_INVALID_AT_INTERRUPT_TIME";

			equal 105 : return "ERROR_SEM_OWNER_DIED";

			equal 106 : return "ERROR_SEM_USER_LIMIT";

			equal 107 : return "ERROR_DISK_CHANGE";

			equal 108 : return "ERROR_DRIVE_LOCKED";

			equal 109 : return "ERROR_BROKEN_PIPE";

			equal 110 : return "ERROR_OPEN_FAILED";

			equal 111 : return "ERROR_BUFFER_OVERFLOW";

			equal 112 : return "ERROR_DISK_FULL";

			equal 113 : return "ERROR_NO_MORE_SEARCH_HANDLES";

			equal 114 : return "ERROR_INVALID_TARGET_HANDLE";

			equal 117 : return "ERROR_INVALID_CATEGORY";

			equal 118 : return "ERROR_INVALID_VERIFY_SWITCH";

			equal 119 : return "ERROR_BAD_DRIVER_LEVEL";

			equal 120 : return "ERROR_CALL_NOT_IMPLEMENTED";

			equal 121 : return "ERROR_SEM_TIMEOUT";

			equal 122 : return "ERROR_INSUFFICIENT_BUFFER";

			equal 123 : return "ERROR_INVALID_NAME";

			equal 124 : return "ERROR_INVALID_LEVEL";

			equal 125 : return "ERROR_NO_VOLUME_LABEL";

			equal 126 : return "ERROR_MOD_NOT_FOUND";

			equal 127 : return "ERROR_PROC_NOT_FOUND";

			equal 128 : return "ERROR_WAIT_NO_CHILDREN";

			equal 129 : return "ERROR_CHILD_NOT_COMPLETE";

			equal 130 : return "ERROR_DIRECT_ACCESS_HANDLE";

			equal 131 : return "ERROR_NEGATIVE_SEEK";

			equal 132 : return "ERROR_SEEK_ON_DEVICE";

			equal 133 : return "ERROR_IS_JOIN_TARGET";

			equal 134 : return "ERROR_IS_JOINED";

			equal 135 : return "ERROR_IS_SUBSTED";

			equal 136 : return "ERROR_NOT_JOINED";

			equal 137 : return "ERROR_NOT_SUBSTED";

			equal 138 : return "ERROR_JOIN_TO_JOIN";

			equal 139 : return "ERROR_SUBST_TO_SUBST";

			equal 140 : return "ERROR_JOIN_TO_SUBST";

			equal 141 : return "ERROR_SUBST_TO_JOIN";

			equal 142 : return "ERROR_BUSY_DRIVE";

			equal 143 : return "ERROR_SAME_DRIVE";

			equal 144 : return "ERROR_DIR_NOT_ROOT";

			equal 145 : return "ERROR_DIR_NOT_EMPTY";

			equal 146 : return "ERROR_IS_SUBST_PATH";

			equal 147 : return "ERROR_IS_JOIN_PATH";

			equal 148 : return "ERROR_PATH_BUSY";

			equal 149 : return "ERROR_IS_SUBST_TARGET";

			equal 150 : return "ERROR_SYSTEM_TRACE";

			equal 151 : return "ERROR_INVALID_EVENT_COUNT";

			equal 152 : return "ERROR_TOO_MANY_MUXWAITERS";

			equal 153 : return "ERROR_INVALID_LIST_FORMAT";

			equal 154 : return "ERROR_LABEL_TOO_LONG";

			equal 155 : return "ERROR_TOO_MANY_TCBS";

			equal 156 : return "ERROR_SIGNAL_REFUSED";

			equal 157 : return "ERROR_DISCARDED";

			equal 158 : return "ERROR_NOT_LOCKED";

			equal 159 : return "ERROR_BAD_THREADID_ADDR";

			equal 160 : return "ERROR_BAD_ARGUMENTS";

			equal 161 : return "ERROR_BAD_PATHNAME";

			equal 162 : return "ERROR_SIGNAL_PENDING";

			equal 164 : return "ERROR_MAX_THRDS_REACHED";

			equal 167 : return "ERROR_LOCK_FAILED";

			equal 170 : return "ERROR_BUSY";

			equal 171 : return "ERROR_DEVICE_SUPPORT_IN_PROGRESS";

			equal 173 : return "ERROR_CANCEL_VIOLATION";

			equal 174 : return "ERROR_ATOMIC_LOCKS_NOT_SUPPORTED";

			equal 180 : return "ERROR_INVALID_SEGMENT_NUMBER";

			equal 182 : return "ERROR_INVALID_ORDINAL";

			equal 183 : return "ERROR_ALREADY_EXISTS";

			equal 186 : return "ERROR_INVALID_FLAG_NUMBER";

			equal 187 : return "ERROR_SEM_NOT_FOUND";

			equal 188 : return "ERROR_INVALID_STARTING_CODESEG";

			equal 189 : return "ERROR_INVALID_STACKSEG";

			equal 190 : return "ERROR_INVALID_MODULETYPE";

			equal 191 : return "ERROR_INVALID_EXE_SIGNATURE";

			equal 192 : return "ERROR_EXE_MARKED_INVALID";

			equal 193 : return "ERROR_BAD_EXE_FORMAT";

			equal 194 : return "ERROR_ITERATED_DATA_EXCEEDS_64k";

			equal 195 : return "ERROR_INVALID_MINALLOCSIZE";

			equal 196 : return "ERROR_DYNLINK_FROM_INVALID_RING";

			equal 197 : return "ERROR_IOPL_NOT_ENABLED";

			equal 198 : return "ERROR_INVALID_SEGDPL";

			equal 199 : return "ERROR_AUTODATASEG_EXCEEDS_64k";

			equal 200 : return "ERROR_RING2SEG_MUST_BE_MOVABLE";

			equal 201 : return "ERROR_RELOC_CHAIN_XEEDS_SEGLIM";

			equal 202 : return "ERROR_INFLOOP_IN_RELOC_CHAIN";

			equal 203 : return "ERROR_ENVVAR_NOT_FOUND";

			equal 205 : return "ERROR_NO_SIGNAL_SENT";

			equal 206 : return "ERROR_FILENAME_EXCED_RANGE";

			equal 207 : return "ERROR_RING2_STACK_IN_USE";

			equal 208 : return "ERROR_META_EXPANSION_TOO_LONG";

			equal 209 : return "ERROR_INVALID_SIGNAL_NUMBER";

			equal 210 : return "ERROR_THREAD_1_INACTIVE";

			equal 212 : return "ERROR_LOCKED";

			equal 214 : return "ERROR_TOO_MANY_MODULES";

			equal 215 : return "ERROR_NESTING_NOT_ALLOWED";

			equal 216 : return "ERROR_EXE_MACHINE_TYPE_MISMATCH";

			equal 217 : return "ERROR_EXE_CANNOT_MODIFY_SIGNED_BINARY";

			equal 218 : return "ERROR_EXE_CANNOT_MODIFY_STRONG_SIGNED_BINARY";

			equal 220 : return "ERROR_FILE_CHECKED_OUT";

			equal 221 : return "ERROR_CHECKOUT_REQUIRED";

			equal 222 : return "ERROR_BAD_FILE_TYPE";

			equal 223 : return "ERROR_FILE_TOO_LARGE";

			equal 224 : return "ERROR_FORMS_AUTH_REQUIRED";

			equal 225 : return "ERROR_VIRUS_INFECTED";

			equal 226 : return "ERROR_VIRUS_DELETED";

			equal 229 : return "ERROR_PIPE_LOCAL";

			equal 230 : return "ERROR_BAD_PIPE";

			equal 231 : return "ERROR_PIPE_BUSY";

			equal 232 : return "ERROR_NO_DATA";

			equal 233 : return "ERROR_PIPE_NOT_CONNECTED";

			equal 234 : return "ERROR_MORE_DATA";

			equal 240 : return "ERROR_VC_DISCONNECTED";

			equal 254 : return "ERROR_INVALID_EA_NAME";

			equal 255 : return "ERROR_EA_LIST_INCONSISTENT";

			equal 258 : return "WAIT_TIMEOUT";

			equal 259 : return "ERROR_NO_MORE_ITEMS";

			equal 266 : return "ERROR_CANNOT_COPY";

			equal 267 : return "ERROR_DIRECTORY";

			equal 275 : return "ERROR_EAS_DIDNT_FIT";

			equal 276 : return "ERROR_EA_FILE_CORRUPT";

			equal 277 : return "ERROR_EA_TABLE_FULL";

			equal 278 : return "ERROR_INVALID_EA_HANDLE";

			equal 282 : return "ERROR_EAS_NOT_SUPPORTED";

			equal 288 : return "ERROR_NOT_OWNER";

			equal 298 : return "ERROR_TOO_MANY_POSTS";

			equal 299 : return "ERROR_PARTIAL_COPY";

			equal 300 : return "ERROR_OPLOCK_NOT_GRANTED";

			equal 301 : return "ERROR_INVALID_OPLOCK_PROTOCOL";

			equal 302 : return "ERROR_DISK_TOO_FRAGMENTED";

			equal 303 : return "ERROR_DELETE_PENDING";

			equal 304 : return "ERROR_INCOMPATIBLE_WITH_GLOBAL_SHORT_NAME_REGISTRY_SETTING";

			equal 305 : return "ERROR_SHORT_NAMES_NOT_ENABLED_ON_VOLUME";

			equal 306 : return "ERROR_SECURITY_STREAM_IS_INCONSISTENT";

			equal 307 : return "ERROR_INVALID_LOCK_RANGE";

			equal 308 : return "ERROR_IMAGE_SUBSYSTEM_NOT_PRESENT";

			equal 309 : return "ERROR_NOTIFICATION_GUID_ALREADY_DEFINED";

			equal 310 : return "ERROR_INVALID_EXCEPTION_HANDLER";

			equal 311 : return "ERROR_DUPLICATE_PRIVILEGES";

			equal 312 : return "ERROR_NO_RANGES_PROCESSED";

			equal 313 : return "ERROR_NOT_ALLOWED_ON_SYSTEM_FILE";

			equal 314 : return "ERROR_DISK_RESOURCES_EXHAUSTED";

			equal 315 : return "ERROR_INVALID_TOKEN";

			equal 316 : return "ERROR_DEVICE_FEATURE_NOT_SUPPORTED";

			equal 317 : return "ERROR_MR_MID_NOT_FOUND";

			equal 318 : return "ERROR_SCOPE_NOT_FOUND";

			equal 319 : return "ERROR_UNDEFINED_SCOPE";

			equal 320 : return "ERROR_INVALID_CAP";

			equal 321 : return "ERROR_DEVICE_UNREACHABLE";

			equal 322 : return "ERROR_DEVICE_NO_RESOURCES";

			equal 323 : return "ERROR_DATA_CHECKSUM_ERROR";

			equal 324 : return "ERROR_INTERMIXED_KERNEL_EA_OPERATION";

			equal 326 : return "ERROR_FILE_LEVEL_TRIM_NOT_SUPPORTED";

			equal 327 : return "ERROR_OFFSET_ALIGNMENT_VIOLATION";

			equal 328 : return "ERROR_INVALID_FIELD_IN_PARAMETER_LIST";

			equal 329 : return "ERROR_OPERATION_IN_PROGRESS";

			equal 330 : return "ERROR_BAD_DEVICE_PATH";

			equal 331 : return "ERROR_TOO_MANY_DESCRIPTORS";

			equal 332 : return "ERROR_SCRUB_DATA_DISABLED";

			equal 333 : return "ERROR_NOT_REDUNDANT_STORAGE";

			equal 334 : return "ERROR_RESIDENT_FILE_NOT_SUPPORTED";

			equal 335 : return "ERROR_COMPRESSED_FILE_NOT_SUPPORTED";

			equal 336 : return "ERROR_DIRECTORY_NOT_SUPPORTED";

			equal 337 : return "ERROR_NOT_READ_FROM_COPY";

			equal 350 : return "ERROR_FAIL_NOACTION_REBOOT";

			equal 351 : return "ERROR_FAIL_SHUTDOWN";

			equal 352 : return "ERROR_FAIL_RESTART";

			equal 353 : return "ERROR_MAX_SESSIONS_REACHED";

			equal 400 : return "ERROR_THREAD_MODE_ALREADY_BACKGROUND";

			equal 401 : return "ERROR_THREAD_MODE_NOT_BACKGROUND";

			equal 402 : return "ERROR_PROCESS_MODE_ALREADY_BACKGROUND";

			equal 403 : return "ERROR_PROCESS_MODE_NOT_BACKGROUND";

			equal 487 : return "ERROR_INVALID_ADDRESS";

			//------------------------------------------------------------------------

			equal 500 : return "ERROR_USER_PROFILE_LOAD";

			equal 534 : return "ERROR_ARITHMETIC_OVERFLOW";

			equal 535 : return "ERROR_PIPE_CONNECTED";

			equal 536 : return "ERROR_PIPE_LISTENING";

			equal 537 : return "ERROR_VERIFIER_STOP";

			equal 538 : return "ERROR_ABIOS_ERROR";

			equal 539 : return "ERROR_WX86_WARNING";

			equal 540 : return "ERROR_WX86_ERROR";

			equal 541 : return "ERROR_TIMER_NOT_CANCELED";

			equal 542 : return "ERROR_UNWIND";

			equal 543 : return "ERROR_BAD_STACK";

			equal 544 : return "ERROR_INVALID_UNWIND_TARGET";

			equal 545 : return "ERROR_INVALID_PORT_ATTRIBUTES";

			equal 546 : return "ERROR_PORT_MESSAGE_TOO_LONG";

			equal 547 : return "ERROR_INVALID_QUOTA_LOWER";

			equal 548 : return "ERROR_DEVICE_ALREADY_ATTACHED";

			equal 549 : return "ERROR_INSTRUCTION_MISALIGNMENT";

			equal 550 : return "ERROR_PROFILING_NOT_STARTED";

			equal 551 : return "ERROR_PROFILING_NOT_STOPPED";

			equal 552 : return "ERROR_COULD_NOT_INTERPRET";

			equal 553 : return "ERROR_PROFILING_AT_LIMIT";

			equal 554 : return "ERROR_CANT_WAIT";

			equal 555 : return "ERROR_CANT_TERMINATE_SELF";

			equal 556 : return "ERROR_UNEXPECTED_MM_CREATE_ERR";

			equal 557 : return "ERROR_UNEXPECTED_MM_MAP_ERROR";

			equal 558 : return "ERROR_UNEXPECTED_MM_EXTEND_ERR";

			equal 559 : return "ERROR_BAD_FUNCTION_TABLE";

			equal 560 : return "ERROR_NO_GUID_TRANSLATION";

			equal 561 : return "ERROR_INVALID_LDT_SIZE";

			equal 563 : return "ERROR_INVALID_LDT_OFFSET";

			equal 564 : return "ERROR_INVALID_LDT_DESCRIPTOR";

			equal 565 : return "ERROR_TOO_MANY_THREADS";

			equal 566 : return "ERROR_THREAD_NOT_IN_PROCESS";

			equal 567 : return "ERROR_PAGEFILE_QUOTA_EXCEEDED";

			equal 568 : return "ERROR_LOGON_SERVER_CONFLICT";

			equal 569 : return "ERROR_SYNCHRONIZATION_REQUIRED";

			equal 570 : return "ERROR_NET_OPEN_FAILED";

			equal 571 : return "ERROR_IO_PRIVILEGE_FAILED";

			equal 572 : return "ERROR_CONTROL_C_EXIT";

			equal 573 : return "ERROR_MISSING_SYSTEMFILE";

			equal 574 : return "ERROR_UNHANDLED_EXCEPTION";

			equal 575 : return "ERROR_APP_INIT_FAILURE";

			equal 576 : return "ERROR_PAGEFILE_CREATE_FAILED";

			equal 577 : return "ERROR_INVALID_IMAGE_HASH";

			equal 578 : return "ERROR_NO_PAGEFILE";

			equal 579 : return "ERROR_ILLEGAL_FLOAT_CONTEXT";

			equal 580 : return "ERROR_NO_EVENT_PAIR";

			equal 581 : return "ERROR_DOMAIN_CTRLR_CONFIG_ERROR";

			equal 582 : return "ERROR_ILLEGAL_CHARACTER";

			equal 583 : return "ERROR_UNDEFINED_CHARACTER";

			equal 584 : return "ERROR_FLOPPY_VOLUME";

			equal 585 : return "ERROR_BIOS_FAILED_TO_CONNECT_INTERRUPT";

			equal 586 : return "ERROR_BACKUP_CONTROLLER";

			equal 587 : return "ERROR_MUTANT_LIMIT_EXCEEDED";

			equal 588 : return "ERROR_FS_DRIVER_REQUIRED";

			equal 589 : return "ERROR_CANNOT_LOAD_REGISTRY_FILE";

			equal 590 : return "ERROR_DEBUG_ATTACH_FAILED";

			equal 591 : return "ERROR_SYSTEM_PROCESS_TERMINATED";

			equal 592 : return "ERROR_DATA_NOT_ACCEPTED";

			equal 593 : return "ERROR_VDM_HARD_ERROR";

			equal 594 : return "ERROR_DRIVER_CANCEL_TIMEOUT";

			equal 595 : return "ERROR_REPLY_MESSAGE_MISMATCH";

			equal 596 : return "ERROR_LOST_WRITEBEHIND_DATA";

			equal 597 : return "ERROR_CLIENT_SERVER_PARAMETERS_INVALID";

			equal 598 : return "ERROR_NOT_TINY_STREAM";

			equal 599 : return "ERROR_STACK_OVERFLOW_READ";

			equal 600 : return "ERROR_CONVERT_TO_LARGE";

			equal 601 : return "ERROR_FOUND_OUT_OF_SCOPE";

			equal 602 : return "ERROR_ALLOCATE_BUCKET";

			equal 603 : return "ERROR_MARSHALL_OVERFLOW";

			equal 604 : return "ERROR_INVALID_VARIANT";

			equal 605 : return "ERROR_BAD_COMPRESSION_BUFFER";

			equal 606 : return "ERROR_AUDIT_FAILED";

			equal 607 : return "ERROR_TIMER_RESOLUTION_NOT_SET";

			equal 608 : return "ERROR_INSUFFICIENT_LOGON_INFO";

			equal 609 : return "ERROR_BAD_DLL_ENTRYPOINT";

			equal 610 : return "ERROR_BAD_SERVICE_ENTRYPOINT";

			equal 611 : return "ERROR_IP_ADDRESS_CONFLICT1";

			equal 612 : return "ERROR_IP_ADDRESS_CONFLICT2";

			equal 613 : return "ERROR_REGISTRY_QUOTA_LIMIT";

			equal 614 : return "ERROR_NO_CALLBACK_ACTIVE";

			equal 615 : return "ERROR_PWD_TOO_SHORT";

			equal 616 : return "ERROR_PWD_TOO_RECENT";

			equal 617 : return "ERROR_PWD_HISTORY_CONFLICT";

			equal 618 : return "ERROR_UNSUPPORTED_COMPRESSION";

			equal 619 : return "ERROR_INVALID_HW_PROFILE";

			equal 620 : return "ERROR_INVALID_PLUGPLAY_DEVICE_PATH";

			equal 621 : return "ERROR_QUOTA_LIST_INCONSISTENT";

			equal 622 : return "ERROR_EVALUATION_EXPIRATION";

			equal 623 : return "ERROR_ILLEGAL_DLL_RELOCATION";

			equal 624 : return "ERROR_DLL_INIT_FAILED_LOGOFF";

			equal 625 : return "ERROR_VALIDATE_CONTINUE";

			equal 626 : return "ERROR_NO_MORE_MATCHES";

			equal 627 : return "ERROR_RANGE_LIST_CONFLICT";

			equal 628 : return "ERROR_SERVER_SID_MISMATCH";

			equal 629 : return "ERROR_CANT_ENABLE_DENY_ONLY";

			equal 630 : return "ERROR_FLOAT_MULTIPLE_FAULTS";

			equal 631 : return "ERROR_FLOAT_MULTIPLE_TRAPS";

			equal 632 : return "ERROR_NOINTERFACE";

			equal 633 : return "ERROR_DRIVER_FAILED_SLEEP";

			equal 634 : return "ERROR_CORRUPT_SYSTEM_FILE";

			equal 635 : return "ERROR_COMMITMENT_MINIMUM";

			equal 636 : return "ERROR_PNP_RESTART_ENUMERATION";

			equal 637 : return "ERROR_SYSTEM_IMAGE_BAD_SIGNATURE";

			equal 638 : return "ERROR_PNP_REBOOT_REQUIRED";

			equal 639 : return "ERROR_INSUFFICIENT_POWER";

			equal 640 : return "ERROR_MULTIPLE_FAULT_VIOLATION";

			equal 641 : return "ERROR_SYSTEM_SHUTDOWN";

			equal 642 : return "ERROR_PORT_NOT_SET";

			equal 643 : return "ERROR_DS_VERSION_CHECK_FAILURE";

			equal 644 : return "ERROR_RANGE_NOT_FOUND";

			equal 646 : return "ERROR_NOT_SAFE_MODE_DRIVER";

			equal 647 : return "ERROR_FAILED_DRIVER_ENTRY";

			equal 648 : return "ERROR_DEVICE_ENUMERATION_ERROR";

			equal 649 : return "ERROR_MOUNT_POINT_NOT_RESOLVED";

			equal 650 : return "ERROR_INVALID_DEVICE_OBJECT_PARAMETER";

			equal 651 : return "ERROR_MCA_OCCURED";

			equal 652 : return "ERROR_DRIVER_DATABASE_ERROR";

			equal 653 : return "ERROR_SYSTEM_HIVE_TOO_LARGE";

			equal 654 : return "ERROR_DRIVER_FAILED_PRIOR_UNLOAD";

			equal 655 : return "ERROR_VOLSNAP_PREPARE_HIBERNATE";

			equal 656 : return "ERROR_HIBERNATION_FAILURE";

			equal 657 : return "ERROR_PWD_TOO_LONG";

			equal 665 : return "ERROR_FILE_SYSTEM_LIMITATION";

			equal 668 : return "ERROR_ASSERTION_FAILURE";

			equal 669 : return "ERROR_ACPI_ERROR";

			equal 670 : return "ERROR_WOW_ASSERTION";

			equal 671 : return "ERROR_PNP_BAD_MPS_TABLE";

			equal 672 : return "ERROR_PNP_TRANSLATION_FAILED";

			equal 673 : return "ERROR_PNP_IRQ_TRANSLATION_FAILED";

			equal 674 : return "ERROR_PNP_INVALID_ID";

			equal 675 : return "ERROR_WAKE_SYSTEM_DEBUGGER";

			equal 676 : return "ERROR_HANDLES_CLOSED";

			equal 677 : return "ERROR_EXTRANEOUS_INFORMATION";

			equal 678 : return "ERROR_RXACT_COMMIT_NECESSARY";

			equal 679 : return "ERROR_MEDIA_CHECK";

			equal 680 : return "ERROR_GUID_SUBSTITUTION_MADE";

			equal 681 : return "ERROR_STOPPED_ON_SYMLINK";

			equal 682 : return "ERROR_LONGJUMP";

			equal 683 : return "ERROR_PLUGPLAY_QUERY_VETOED";

			equal 684 : return "ERROR_UNWIND_CONSOLIDATE";

			equal 685 : return "ERROR_REGISTRY_HIVE_RECOVERED";

			equal 686 : return "ERROR_DLL_MIGHT_BE_INSECURE";

			equal 687 : return "ERROR_DLL_MIGHT_BE_INCOMPATIBLE";

			equal 688 : return "ERROR_DBG_EXCEPTION_NOT_HANDLED";

			equal 689 : return "ERROR_DBG_REPLY_LATER";

			equal 690 : return "ERROR_DBG_UNABLE_TO_PROVIDE_HANDLE";

			equal 691 : return "ERROR_DBG_TERMINATE_THREAD";

			equal 692 : return "ERROR_DBG_TERMINATE_PROCESS";

			equal 693 : return "ERROR_DBG_CONTROL_C";

			equal 694 : return "ERROR_DBG_PRINTEXCEPTION_C";

			equal 695 : return "ERROR_DBG_RIPEXCEPTION";

			equal 696 : return "ERROR_DBG_CONTROL_BREAK";

			equal 697 : return "ERROR_DBG_COMMAND_EXCEPTION";

			equal 698 : return "ERROR_OBJECT_NAME_EXISTS";

			equal 699 : return "ERROR_THREAD_WAS_SUSPENDED";

			equal 700 : return "ERROR_IMAGE_NOT_AT_BASE";

			equal 701 : return "ERROR_RXACT_STATE_CREATED";

			equal 702 : return "ERROR_SEGMENT_NOTIFICATION";

			equal 703 : return "ERROR_BAD_CURRENT_DIRECTORY";

			equal 704 : return "ERROR_FT_READ_RECOVERY_FROM_BACKUP";

			equal 705 : return "ERROR_FT_WRITE_RECOVERY";

			equal 706 : return "ERROR_IMAGE_MACHINE_TYPE_MISMATCH";

			equal 707 : return "ERROR_RECEIVE_PARTIAL";

			equal 708 : return "ERROR_RECEIVE_EXPEDITED";

			equal 709 : return "ERROR_RECEIVE_PARTIAL_EXPEDITED";

			equal 710 : return "ERROR_EVENT_DONE";

			equal 711 : return "ERROR_EVENT_PENDING";

			equal 712 : return "ERROR_CHECKING_FILE_SYSTEM";

			equal 713 : return "ERROR_FATAL_APP_EXIT";

			equal 714 : return "ERROR_PREDEFINED_HANDLE";

			equal 715 : return "ERROR_WAS_UNLOCKED";

			equal 716 : return "ERROR_SERVICE_NOTIFICATION";

			equal 717 : return "ERROR_WAS_LOCKED";

			equal 718 : return "ERROR_LOG_HARD_ERROR";

			equal 719 : return "ERROR_ALREADY_WIN32";

			equal 720 : return "ERROR_IMAGE_MACHINE_TYPE_MISMATCH_EXE";

			equal 721 : return "ERROR_NO_YIELD_PERFORMED";

			equal 722 : return "ERROR_TIMER_RESUME_IGNORED";

			equal 723 : return "ERROR_ARBITRATION_UNHANDLED";

			equal 724 : return "ERROR_CARDBUS_NOT_SUPPORTED";

			equal 725 : return "ERROR_MP_PROCESSOR_MISMATCH";

			equal 726 : return "ERROR_HIBERNATED";

			equal 727 : return "ERROR_RESUME_HIBERNATION";

			equal 728 : return "ERROR_FIRMWARE_UPDATED";

			equal 729 : return "ERROR_DRIVERS_LEAKING_LOCKED_PAGES";

			equal 730 : return "ERROR_WAKE_SYSTEM";

			equal 731 : return "ERROR_WAIT_1";

			equal 732 : return "ERROR_WAIT_2";

			equal 733 : return "ERROR_WAIT_3";

			equal 734 : return "ERROR_WAIT_63";

			equal 735 : return "ERROR_ABANDONED_WAIT_0";

			equal 736 : return "ERROR_ABANDONED_WAIT_63";

			equal 737 : return "ERROR_USER_APC";

			equal 738 : return "ERROR_KERNEL_APC";

			equal 739 : return "ERROR_ALERTED";

			equal 740 : return "ERROR_ELEVATION_REQUIRED";

			equal 741 : return "ERROR_REPARSE";

			equal 742 : return "ERROR_OPLOCK_BREAK_IN_PROGRESS";

			equal 743 : return "ERROR_VOLUME_MOUNTED";

			equal 744 : return "ERROR_RXACT_COMMITTED";

			equal 745 : return "ERROR_NOTIFY_CLEANUP";

			equal 746 : return "ERROR_PRIMARY_TRANSPORT_CONNECT_FAILED";

			equal 747 : return "ERROR_PAGE_FAULT_TRANSITION";

			equal 748 : return "ERROR_PAGE_FAULT_DEMAND_ZERO";

			equal 749 : return "ERROR_PAGE_FAULT_COPY_ON_WRITE";

			equal 750 : return "ERROR_PAGE_FAULT_GUARD_PAGE";

			equal 751 : return "ERROR_PAGE_FAULT_PAGING_FILE";

			equal 752 : return "ERROR_CACHE_PAGE_LOCKED";

			equal 753 : return "ERROR_CRASH_DUMP";

			equal 754 : return "ERROR_BUFFER_ALL_ZEROS";

			equal 755 : return "ERROR_REPARSE_OBJECT";

			equal 756 : return "ERROR_RESOURCE_REQUIREMENTS_CHANGED";

			equal 757 : return "ERROR_TRANSLATION_COMPLETE";

			equal 758 : return "ERROR_NOTHING_TO_TERMINATE";

			equal 759 : return "ERROR_PROCESS_NOT_IN_JOB";

			equal 760 : return "ERROR_PROCESS_IN_JOB";

			equal 761 : return "ERROR_VOLSNAP_HIBERNATE_READY";

			equal 762 : return "ERROR_FSFILTER_OP_COMPLETED_SUCCESSFULLY";

			equal 763 : return "ERROR_INTERRUPT_VECTOR_ALREADY_CONNECTED";

			equal 764 : return "ERROR_INTERRUPT_STILL_CONNECTED";

			equal 765 : return "ERROR_WAIT_FOR_OPLOCK";

			equal 766 : return "ERROR_DBG_EXCEPTION_HANDLED";

			equal 767 : return "ERROR_DBG_CONTINUE";

			equal 768 : return "ERROR_CALLBACK_POP_STACK";

			equal 769 : return "ERROR_COMPRESSION_DISABLED";

			equal 770 : return "ERROR_CANTFETCHBACKWARDS";

			equal 771 : return "ERROR_CANTSCROLLBACKWARDS";

			equal 772 : return "ERROR_ROWSNOTRELEASED";

			equal 773 : return "ERROR_BAD_ACCESSOR_FLAGS";

			equal 774 : return "ERROR_ERRORS_ENCOUNTERED";

			equal 775 : return "ERROR_NOT_CAPABLE";

			equal 776 : return "ERROR_REQUEST_OUT_OF_SEQUENCE";

			equal 777 : return "ERROR_VERSION_PARSE_ERROR";

			equal 778 : return "ERROR_BADSTARTPOSITION";

			equal 779 : return "ERROR_MEMORY_HARDWARE";

			equal 780 : return "ERROR_DISK_REPAIR_DISABLED";

			equal 781 : return "ERROR_INSUFFICIENT_RESOURCE_FOR_SPECIFIED_SHARED_SECTION_SIZE";

			equal 782 : return "ERROR_SYSTEM_POWERSTATE_TRANSITION";

			equal 783 : return "ERROR_SYSTEM_POWERSTATE_COMPLEX_TRANSITION";

			equal 784 : return "ERROR_MCA_EXCEPTION";

			equal 785 : return "ERROR_ACCESS_AUDIT_BY_POLICY";

			equal 786 : return "ERROR_ACCESS_DISABLED_NO_SAFER_UI_BY_POLICY";

			equal 787 : return "ERROR_ABANDON_HIBERFILE";

			equal 788 : return "ERROR_LOST_WRITEBEHIND_DATA_NETWORK_DISCONNECTED";

			equal 789 : return "ERROR_LOST_WRITEBEHIND_DATA_NETWORK_SERVER_ERROR";

			equal 790 : return "ERROR_LOST_WRITEBEHIND_DATA_LOCAL_DISK_ERROR";

			equal 791 : return "ERROR_BAD_MCFG_TABLE";

			equal 792 : return "ERROR_DISK_REPAIR_REDIRECTED";

			equal 793 : return "ERROR_DISK_REPAIR_UNSUCCESSFUL";

			equal 794 : return "ERROR_CORRUPT_LOG_OVERFULL";

			equal 795 : return "ERROR_CORRUPT_LOG_CORRUPTED";

			equal 796 : return "ERROR_CORRUPT_LOG_UNAVAILABLE";

			equal 797 : return "ERROR_CORRUPT_LOG_DELETED_FULL";

			equal 798 : return "ERROR_CORRUPT_LOG_CLEARED";

			equal 799 : return "ERROR_ORPHAN_NAME_EXHAUSTED";

			equal 800 : return "ERROR_OPLOCK_SWITCHED_TO_NEW_HANDLE";

			equal 801 : return "ERROR_CANNOT_GRANT_REQUESTED_OPLOCK";

			equal 802 : return "ERROR_CANNOT_BREAK_OPLOCK";

			equal 803 : return "ERROR_OPLOCK_HANDLE_CLOSED";

			equal 804 : return "ERROR_NO_ACE_CONDITION";

			equal 805 : return "ERROR_INVALID_ACE_CONDITION";

			equal 806 : return "ERROR_FILE_HANDLE_REVOKED";

			equal 807 : return "ERROR_IMAGE_AT_DIFFERENT_BASE";

			equal 994 : return "ERROR_EA_ACCESS_DENIED";

			equal 995 : return "ERROR_OPERATION_ABORTED";

			equal 996 : return "ERROR_IO_INCOMPLETE";

			equal 997 : return "ERROR_IO_PENDING";

			equal 998 : return "ERROR_NOACCESS";

			equal 999 : return "ERROR_SWAPERROR";

			//------------------------------------------------------------------------

			equal 1001 : return "ERROR_STACK_OVERFLOW";

			equal 1002 : return "ERROR_INVALID_MESSAGE";

			equal 1003 : return "ERROR_CAN_NOT_COMPLETE";

			equal 1004 : return "ERROR_INVALID_FLAGS";

			equal 1005 : return "ERROR_UNRECOGNIZED_VOLUME";

			equal 1006 : return "ERROR_FILE_INVALID";

			equal 1007 : return "ERROR_FULLSCREEN_MODE";

			equal 1008 : return "ERROR_NO_TOKEN";

			equal 1009 : return "ERROR_BADDB";

			equal 1010 : return "ERROR_BADKEY";

			equal 1011 : return "ERROR_CANTOPEN";

			equal 1012 : return "ERROR_CANTREAD";

			equal 1013 : return "ERROR_CANTWRITE";

			equal 1014 : return "ERROR_REGISTRY_RECOVERED";

			equal 1015 : return "ERROR_REGISTRY_CORRUPT";

			equal 1016 : return "ERROR_REGISTRY_IO_FAILED";

			equal 1017 : return "ERROR_NOT_REGISTRY_FILE";

			equal 1018 : return "ERROR_KEY_DELETED";

			equal 1019 : return "ERROR_NO_LOG_SPACE";

			equal 1020 : return "ERROR_KEY_HAS_CHILDREN";

			equal 1021 : return "ERROR_CHILD_MUST_BE_VOLATILE";

			equal 1022 : return "ERROR_NOTIFY_ENUM_DIR";

			equal 1051 : return "ERROR_DEPENDENT_SERVICES_RUNNING";

			equal 1052 : return "ERROR_INVALID_SERVICE_CONTROL";

			equal 1053 : return "ERROR_SERVICE_REQUEST_TIMEOUT";

			equal 1054 : return "ERROR_SERVICE_NO_THREAD";

			equal 1055 : return "ERROR_SERVICE_DATABASE_LOCKED";

			equal 1056 : return "ERROR_SERVICE_ALREADY_RUNNING";

			equal 1057 : return "ERROR_INVALID_SERVICE_ACCOUNT";

			equal 1058 : return "ERROR_SERVICE_DISABLED";

			equal 1059 : return "ERROR_CIRCULAR_DEPENDENCY";

			equal 1060 : return "ERROR_SERVICE_DOES_NOT_EXIST";

			equal 1061 : return "ERROR_SERVICE_CANNOT_ACCEPT_CTRL";

			equal 1062 : return "ERROR_SERVICE_NOT_ACTIVE";

			equal 1063 : return "ERROR_FAILED_SERVICE_CONTROLLER_CONNECT";

			equal 1064 : return "ERROR_EXCEPTION_IN_SERVICE";

			equal 1065 : return "ERROR_DATABASE_DOES_NOT_EXIST";

			equal 1066 : return "ERROR_SERVICE_SPECIFIC_ERROR";

			equal 1067 : return "ERROR_PROCESS_ABORTED";

			equal 1068 : return "ERROR_SERVICE_DEPENDENCY_FAIL";

			equal 1069 : return "ERROR_SERVICE_LOGON_FAILED";

			equal 1070 : return "ERROR_SERVICE_START_HANG";

			equal 1071 : return "ERROR_INVALID_SERVICE_LOCK";

			equal 1072 : return "ERROR_SERVICE_MARKED_FOR_DELETE";

			equal 1073 : return "ERROR_SERVICE_EXISTS";

			equal 1074 : return "ERROR_ALREADY_RUNNING_LKG";

			equal 1075 : return "ERROR_SERVICE_DEPENDENCY_DELETED";

			equal 1076 : return "ERROR_BOOT_ALREADY_ACCEPTED";

			equal 1077 : return "ERROR_SERVICE_NEVER_STARTED";

			equal 1078 : return "ERROR_DUPLICATE_SERVICE_NAME";

			equal 1079 : return "ERROR_DIFFERENT_SERVICE_ACCOUNT";

			equal 1080 : return "ERROR_CANNOT_DETECT_DRIVER_FAILURE";

			equal 1081 : return "ERROR_CANNOT_DETECT_PROCESS_ABORT";

			equal 1082 : return "ERROR_NO_RECOVERY_PROGRAM";

			equal 1083 : return "ERROR_SERVICE_NOT_IN_EXE";

			equal 1084 : return "ERROR_NOT_SAFEBOOT_SERVICE";

			equal 1100 : return "ERROR_END_OF_MEDIA";

			equal 1101 : return "ERROR_FILEMARK_DETECTED";

			equal 1102 : return "ERROR_BEGINNING_OF_MEDIA";

			equal 1103 : return "ERROR_SETMARK_DETECTED";

			equal 1104 : return "ERROR_NO_DATA_DETECTED";

			equal 1105 : return "ERROR_PARTITION_FAILURE";

			equal 1106 : return "ERROR_INVALID_BLOCK_LENGTH";

			equal 1107 : return "ERROR_DEVICE_NOT_PARTITIONED";

			equal 1108 : return "ERROR_UNABLE_TO_LOCK_MEDIA";

			equal 1109 : return "ERROR_UNABLE_TO_UNLOAD_MEDIA";

			equal 1110 : return "ERROR_MEDIA_CHANGED";

			equal 1111 : return "ERROR_BUS_RESET";

			equal 1112 : return "ERROR_NO_MEDIA_IN_DRIVE";

			equal 1113 : return "ERROR_NO_UNICODE_TRANSLATION";

			equal 1114 : return "ERROR_DLL_INIT_FAILED";

			equal 1115 : return "ERROR_SHUTDOWN_IN_PROGRESS";

			equal 1116 : return "ERROR_NO_SHUTDOWN_IN_PROGRESS";

			equal 1117 : return "ERROR_IO_DEVICE";

			equal 1118 : return "ERROR_SERIAL_NO_DEVICE";

			equal 1119 : return "ERROR_IRQ_BUSY";

			equal 1120 : return "ERROR_MORE_WRITES";

			equal 1121 : return "ERROR_COUNTER_TIMEOUT";

			equal 1122 : return "ERROR_FLOPPY_ID_MARK_NOT_FOUND";

			equal 1123 : return "ERROR_FLOPPY_WRONG_CYLINDER";

			equal 1124 : return "ERROR_FLOPPY_UNKNOWN_ERROR";

			equal 1125 : return "ERROR_FLOPPY_BAD_REGISTERS";

			equal 1126 : return "ERROR_DISK_RECALIBRATE_FAILED";

			equal 1127 : return "ERROR_DISK_OPERATION_FAILED";

			equal 1128 : return "ERROR_DISK_RESET_FAILED";

			equal 1129 : return "ERROR_EOM_OVERFLOW";

			equal 1130 : return "ERROR_NOT_ENOUGH_SERVER_MEMORY";

			equal 1131 : return "ERROR_POSSIBLE_DEADLOCK";

			equal 1132 : return "ERROR_MAPPED_ALIGNMENT";

			equal 1140 : return "ERROR_SET_POWER_STATE_VETOED";

			equal 1141 : return "ERROR_SET_POWER_STATE_FAILED";

			equal 1142 : return "ERROR_TOO_MANY_LINKS";

			equal 1150 : return "ERROR_OLD_WIN_VERSION";

			equal 1151 : return "ERROR_APP_WRONG_OS";

			equal 1152 : return "ERROR_SINGLE_INSTANCE_APP";

			equal 1153 : return "ERROR_RMODE_APP";

			equal 1154 : return "ERROR_INVALID_DLL";

			equal 1155 : return "ERROR_NO_ASSOCIATION";

			equal 1156 : return "ERROR_DDE_FAIL";

			equal 1157 : return "ERROR_DLL_NOT_FOUND";

			equal 1158 : return "ERROR_NO_MORE_USER_HANDLES";

			equal 1159 : return "ERROR_MESSAGE_SYNC_ONLY";

			equal 1160 : return "ERROR_SOURCE_ELEMENT_EMPTY";

			equal 1161 : return "ERROR_DESTINATION_ELEMENT_FULL";

			equal 1162 : return "ERROR_ILLEGAL_ELEMENT_ADDRESS";

			equal 1163 : return "ERROR_MAGAZINE_NOT_PRESENT";

			equal 1164 : return "ERROR_DEVICE_REINITIALIZATION_NEEDED";

			equal 1165 : return "ERROR_DEVICE_REQUIRES_CLEANING";

			equal 1166 : return "ERROR_DEVICE_DOOR_OPEN";

			equal 1167 : return "ERROR_DEVICE_NOT_CONNECTED";

			equal 1168 : return "ERROR_NOT_FOUND";

			equal 1169 : return "ERROR_NO_MATCH";

			equal 1170 : return "ERROR_SET_NOT_FOUND";

			equal 1171 : return "ERROR_POINT_NOT_FOUND";

			equal 1172 : return "ERROR_NO_TRACKING_SERVICE";

			equal 1173 : return "ERROR_NO_VOLUME_ID";

			equal 1175 : return "ERROR_UNABLE_TO_REMOVE_REPLACED";

			equal 1176 : return "ERROR_UNABLE_TO_MOVE_REPLACEMENT";

			equal 1177 : return "ERROR_UNABLE_TO_MOVE_REPLACEMENT_2";

			equal 1178 : return "ERROR_JOURNAL_DELETE_IN_PROGRESS";

			equal 1179 : return "ERROR_JOURNAL_NOT_ACTIVE";

			equal 1180 : return "ERROR_POTENTIAL_FILE_FOUND";

			equal 1181 : return "ERROR_JOURNAL_ENTRY_DELETED";

			equal 1190 : return "ERROR_SHUTDOWN_IS_SCHEDULED";

			equal 1191 : return "ERROR_SHUTDOWN_USERS_LOGGED_ON";

			equal 1200 : return "ERROR_BAD_DEVICE";

			equal 1201 : return "ERROR_CONNECTION_UNAVAIL";

			equal 1202 : return "ERROR_DEVICE_ALREADY_REMEMBERED";

			equal 1203 : return "ERROR_NO_NET_OR_BAD_PATH";

			equal 1204 : return "ERROR_BAD_PROVIDER";

			equal 1205 : return "ERROR_CANNOT_OPEN_PROFILE";

			equal 1206 : return "ERROR_BAD_PROFILE";

			equal 1207 : return "ERROR_NOT_CONTAINER";

			equal 1208 : return "ERROR_EXTENDED_ERROR";

			equal 1209 : return "ERROR_INVALID_GROUPNAME";

			equal 1210 : return "ERROR_INVALID_COMPUTERNAME";

			equal 1211 : return "ERROR_INVALID_EVENTNAME";

			equal 1212 : return "ERROR_INVALID_DOMAINNAME";

			equal 1213 : return "ERROR_INVALID_SERVICENAME";

			equal 1214 : return "ERROR_INVALID_NETNAME";

			equal 1215 : return "ERROR_INVALID_SHARENAME";

			equal 1216 : return "ERROR_INVALID_PASSWORDNAME";

			equal 1217 : return "ERROR_INVALID_MESSAGENAME";

			equal 1218 : return "ERROR_INVALID_MESSAGEDEST";

			equal 1219 : return "ERROR_SESSION_CREDENTIAL_CONFLICT";

			equal 1220 : return "ERROR_REMOTE_SESSION_LIMIT_EXCEEDED";

			equal 1221 : return "ERROR_DUP_DOMAINNAME";

			equal 1222 : return "ERROR_NO_NETWORK";

			equal 1223 : return "ERROR_CANCELLED";

			equal 1224 : return "ERROR_USER_MAPPED_FILE";

			equal 1225 : return "ERROR_CONNECTION_REFUSED";

			equal 1226 : return "ERROR_GRACEFUL_DISCONNECT";

			equal 1227 : return "ERROR_ADDRESS_ALREADY_ASSOCIATED";

			equal 1228 : return "ERROR_ADDRESS_NOT_ASSOCIATED";

			equal 1229 : return "ERROR_CONNECTION_INVALID";

			equal 1230 : return "ERROR_CONNECTION_ACTIVE";

			equal 1231 : return "ERROR_NETWORK_UNREACHABLE";

			equal 1232 : return "ERROR_HOST_UNREACHABLE";

			equal 1233 : return "ERROR_PROTOCOL_UNREACHABLE";

			equal 1234 : return "ERROR_PORT_UNREACHABLE";

			equal 1235 : return "ERROR_REQUEST_ABORTED";

			equal 1236 : return "ERROR_CONNECTION_ABORTED";

			equal 1237 : return "ERROR_RETRY";

			equal 1238 : return "ERROR_CONNECTION_COUNT_LIMIT";

			equal 1239 : return "ERROR_LOGIN_TIME_RESTRICTION";

			equal 1240 : return "ERROR_LOGIN_WKSTA_RESTRICTION";

			equal 1241 : return "ERROR_INCORRECT_ADDRESS";

			equal 1242 : return "ERROR_ALREADY_REGISTERED";

			equal 1243 : return "ERROR_SERVICE_NOT_FOUND";

			equal 1244 : return "ERROR_NOT_AUTHENTICATED";

			equal 1245 : return "ERROR_NOT_LOGGED_ON";

			equal 1246 : return "ERROR_CONTINUE";

			equal 1247 : return "ERROR_ALREADY_INITIALIZED";

			equal 1248 : return "ERROR_NO_MORE_DEVICES";

			equal 1249 : return "ERROR_NO_SUCH_SITE";

			equal 1250 : return "ERROR_DOMAIN_CONTROLLER_EXISTS";

			equal 1251 : return "ERROR_ONLY_IF_CONNECTED";

			equal 1252 : return "ERROR_OVERRIDE_NOCHANGES";

			equal 1253 : return "ERROR_BAD_USER_PROFILE";

			equal 1254 : return "ERROR_NOT_SUPPORTED_ON_SBS";

			equal 1255 : return "ERROR_SERVER_SHUTDOWN_IN_PROGRESS";

			equal 1256 : return "ERROR_HOST_DOWN";

			equal 1257 : return "ERROR_NON_ACCOUNT_SID";

			equal 1258 : return "ERROR_NON_DOMAIN_SID";

			equal 1259 : return "ERROR_APPHELP_BLOCK";

			equal 1260 : return "ERROR_ACCESS_DISABLED_BY_POLICY";

			equal 1261 : return "ERROR_REG_NAT_CONSUMPTION";

			equal 1262 : return "ERROR_CSCSHARE_OFFLINE";

			equal 1263 : return "ERROR_PKINIT_FAILURE";

			equal 1264 : return "ERROR_SMARTCARD_SUBSYSTEM_FAILURE";

			equal 1265 : return "ERROR_DOWNGRADE_DETECTED";

			equal 1271 : return "ERROR_MACHINE_LOCKED";

			equal 1273 : return "ERROR_CALLBACK_SUPPLIED_INVALID_DATA";

			equal 1274 : return "ERROR_SYNC_FOREGROUND_REFRESH_REQUIRED";

			equal 1275 : return "ERROR_DRIVER_BLOCKED";

			equal 1276 : return "ERROR_INVALID_IMPORT_OF_NON_DLL";

			equal 1277 : return "ERROR_ACCESS_DISABLED_WEBBLADE";

			equal 1278 : return "ERROR_ACCESS_DISABLED_WEBBLADE_TAMPER";

			equal 1279 : return "ERROR_RECOVERY_FAILURE";

			equal 1280 : return "ERROR_ALREADY_FIBER";

			equal 1281 : return "ERROR_ALREADY_THREAD";

			equal 1282 : return "ERROR_STACK_BUFFER_OVERRUN";

			equal 1283 : return "ERROR_PARAMETER_QUOTA_EXCEEDED";

			equal 1284 : return "ERROR_DEBUGGER_INACTIVE";

			equal 1285 : return "ERROR_DELAY_LOAD_FAILED";

			equal 1286 : return "ERROR_VDM_DISALLOWED";

			equal 1287 : return "ERROR_UNIDENTIFIED_ERROR";

			equal 1288 : return "ERROR_INVALID_CRUNTIME_PARAMETER";

			equal 1289 : return "ERROR_BEYOND_VDL";

			equal 1290 : return "ERROR_INCOMPATIBLE_SERVICE_SID_TYPE";

			equal 1291 : return "ERROR_DRIVER_PROCESS_TERMINATED";

			equal 1292 : return "ERROR_IMPLEMENTATION_LIMIT";

			equal 1293 : return "ERROR_PROCESS_IS_PROTECTED";

			equal 1294 : return "ERROR_SERVICE_NOTIFY_CLIENT_LAGGING";

			equal 1295 : return "ERROR_DISK_QUOTA_EXCEEDED";

			equal 1296 : return "ERROR_CONTENT_BLOCKED";

			equal 1297 : return "ERROR_INCOMPATIBLE_SERVICE_PRIVILEGE";

			equal 1298 : return "ERROR_APP_HANG";

			equal 1299 : return "ERROR_INVALID_LABEL";

			//------------------------------------------------------------------------

			equal 1300 : return "ERROR_NOT_ALL_ASSIGNED";

			equal 1301 : return "ERROR_SOME_NOT_MAPPED";

			equal 1302 : return "ERROR_NO_QUOTAS_FOR_ACCOUNT";

			equal 1303 : return "ERROR_LOCAL_USER_SESSION_KEY";

			equal 1304 : return "ERROR_NULL_LM_PASSWORD";

			equal 1305 : return "ERROR_UNKNOWN_REVISION";

			equal 1306 : return "ERROR_REVISION_MISMATCH";

			equal 1307 : return "ERROR_INVALID_OWNER";

			equal 1308 : return "ERROR_INVALID_PRIMARY_GROUP";

			equal 1309 : return "ERROR_NO_IMPERSONATION_TOKEN";

			equal 1310 : return "ERROR_CANT_DISABLE_MANDATORY";

			equal 1311 : return "ERROR_NO_LOGON_SERVERS";

			equal 1312 : return "ERROR_NO_SUCH_LOGON_SESSION";

			equal 1313 : return "ERROR_NO_SUCH_PRIVILEGE";

			equal 1314 : return "ERROR_PRIVILEGE_NOT_HELD";

			equal 1315 : return "ERROR_INVALID_ACCOUNT_NAME";

			equal 1316 : return "ERROR_USER_EXISTS";

			equal 1317 : return "ERROR_NO_SUCH_USER";

			equal 1318 : return "ERROR_GROUP_EXISTS";

			equal 1319 : return "ERROR_NO_SUCH_GROUP";

			equal 1320 : return "ERROR_MEMBER_IN_GROUP";

			equal 1321 : return "ERROR_MEMBER_NOT_IN_GROUP";

			equal 1322 : return "ERROR_LAST_ADMIN";

			equal 1323 : return "ERROR_WRONG_PASSWORD";

			equal 1324 : return "ERROR_ILL_FORMED_PASSWORD";

			equal 1325 : return "ERROR_PASSWORD_RESTRICTION";

			equal 1326 : return "ERROR_LOGON_FAILURE";

			equal 1327 : return "ERROR_ACCOUNT_RESTRICTION";

			equal 1328 : return "ERROR_INVALID_LOGON_HOURS";

			equal 1329 : return "ERROR_INVALID_WORKSTATION";

			equal 1330 : return "ERROR_PASSWORD_EXPIRED";

			equal 1331 : return "ERROR_ACCOUNT_DISABLED";

			equal 1332 : return "ERROR_NONE_MAPPED";

			equal 1333 : return "ERROR_TOO_MANY_LUIDS_REQUESTED";

			equal 1334 : return "ERROR_LUIDS_EXHAUSTED";

			equal 1335 : return "ERROR_INVALID_SUB_AUTHORITY";

			equal 1336 : return "ERROR_INVALID_ACL";

			equal 1337 : return "ERROR_INVALID_SID";

			equal 1338 : return "ERROR_INVALID_SECURITY_DESCR";

			equal 1340 : return "ERROR_BAD_INHERITANCE_ACL";

			equal 1341 : return "ERROR_SERVER_DISABLED";

			equal 1342 : return "ERROR_SERVER_NOT_DISABLED";

			equal 1343 : return "ERROR_INVALID_ID_AUTHORITY";

			equal 1344 : return "ERROR_ALLOTTED_SPACE_EXCEEDED";

			equal 1345 : return "ERROR_INVALID_GROUP_ATTRIBUTES";

			equal 1346 : return "ERROR_BAD_IMPERSONATION_LEVEL";

			equal 1347 : return "ERROR_CANT_OPEN_ANONYMOUS";

			equal 1348 : return "ERROR_BAD_VALIDATION_CLASS";

			equal 1349 : return "ERROR_BAD_TOKEN_TYPE";

			equal 1350 : return "ERROR_NO_SECURITY_ON_OBJECT";

			equal 1351 : return "ERROR_CANT_ACCESS_DOMAIN_INFO";

			equal 1352 : return "ERROR_INVALID_SERVER_STATE";

			equal 1353 : return "ERROR_INVALID_DOMAIN_STATE";

			equal 1354 : return "ERROR_INVALID_DOMAIN_ROLE";

			equal 1355 : return "ERROR_NO_SUCH_DOMAIN";

			equal 1356 : return "ERROR_DOMAIN_EXISTS";

			equal 1357 : return "ERROR_DOMAIN_LIMIT_EXCEEDED";

			equal 1358 : return "ERROR_INTERNAL_DB_CORRUPTION";

			equal 1359 : return "ERROR_INTERNAL_ERROR";

			equal 1360 : return "ERROR_GENERIC_NOT_MAPPED";

			equal 1361 : return "ERROR_BAD_DESCRIPTOR_FORMAT";

			equal 1362 : return "ERROR_NOT_LOGON_PROCESS";

			equal 1363 : return "ERROR_LOGON_SESSION_EXISTS";

			equal 1364 : return "ERROR_NO_SUCH_PACKAGE";

			equal 1365 : return "ERROR_BAD_LOGON_SESSION_STATE";

			equal 1366 : return "ERROR_LOGON_SESSION_COLLISION";

			equal 1367 : return "ERROR_INVALID_LOGON_TYPE";

			equal 1368 : return "ERROR_CANNOT_IMPERSONATE";

			equal 1369 : return "ERROR_RXACT_INVALID_STATE";

			equal 1370 : return "ERROR_RXACT_COMMIT_FAILURE";

			equal 1371 : return "ERROR_SPECIAL_ACCOUNT";

			equal 1372 : return "ERROR_SPECIAL_GROUP";

			equal 1373 : return "ERROR_SPECIAL_USER";

			equal 1374 : return "ERROR_MEMBERS_PRIMARY_GROUP";

			equal 1375 : return "ERROR_TOKEN_ALREADY_IN_USE";

			equal 1376 : return "ERROR_NO_SUCH_ALIAS";

			equal 1377 : return "ERROR_MEMBER_NOT_IN_ALIAS";

			equal 1378 : return "ERROR_MEMBER_IN_ALIAS";

			equal 1379 : return "ERROR_ALIAS_EXISTS";

			equal 1380 : return "ERROR_LOGON_NOT_GRANTED";

			equal 1381 : return "ERROR_TOO_MANY_SECRETS";

			equal 1382 : return "ERROR_SECRET_TOO_LONG";

			equal 1383 : return "ERROR_INTERNAL_DB_ERROR";

			equal 1384 : return "ERROR_TOO_MANY_CONTEXT_IDS";

			equal 1385 : return "ERROR_LOGON_TYPE_NOT_GRANTED";

			equal 1386 : return "ERROR_NT_CROSS_ENCRYPTION_REQUIRED";

			equal 1387 : return "ERROR_NO_SUCH_MEMBER";

			equal 1388 : return "ERROR_INVALID_MEMBER";

			equal 1389 : return "ERROR_TOO_MANY_SIDS";

			equal 1390 : return "ERROR_LM_CROSS_ENCRYPTION_REQUIRED";

			equal 1391 : return "ERROR_NO_INHERITANCE";

			equal 1392 : return "ERROR_FILE_CORRUPT";

			equal 1393 : return "ERROR_DISK_CORRUPT";

			equal 1394 : return "ERROR_NO_USER_SESSION_KEY";

			equal 1395 : return "ERROR_LICENSE_QUOTA_EXCEEDED";

			equal 1396 : return "ERROR_WRONG_TARGET_NAME";

			equal 1397 : return "ERROR_MUTUAL_AUTH_FAILED";

			equal 1398 : return "ERROR_TIME_SKEW";

			equal 1399 : return "ERROR_CURRENT_DOMAIN_NOT_ALLOWED";

			equal 1400 : return "ERROR_INVALID_WINDOW_HANDLE";

			equal 1401 : return "ERROR_INVALID_MENU_HANDLE";

			equal 1402 : return "ERROR_INVALID_CURSOR_HANDLE";

			equal 1403 : return "ERROR_INVALID_ACCEL_HANDLE";

			equal 1404 : return "ERROR_INVALID_HOOK_HANDLE";

			equal 1405 : return "ERROR_INVALID_DWP_HANDLE";

			equal 1406 : return "ERROR_TLW_WITH_WSCHILD";

			equal 1407 : return "ERROR_CANNOT_FIND_WND_CLASS";

			equal 1408 : return "ERROR_WINDOW_OF_OTHER_THREAD";

			equal 1409 : return "ERROR_HOTKEY_ALREADY_REGISTERED";

			equal 1410 : return "ERROR_CLASS_ALREADY_EXISTS";

			equal 1411 : return "ERROR_CLASS_DOES_NOT_EXIST";

			equal 1412 : return "ERROR_CLASS_HAS_WINDOWS";

			equal 1413 : return "ERROR_INVALID_INDEX";

			equal 1414 : return "ERROR_INVALID_ICON_HANDLE";

			equal 1415 : return "ERROR_PRIVATE_DIALOG_INDEX";

			equal 1416 : return "ERROR_LISTBOX_ID_NOT_FOUND";

			equal 1417 : return "ERROR_NO_WILDCARD_CHARACTERS";

			equal 1418 : return "ERROR_CLIPBOARD_NOT_OPEN";

			equal 1419 : return "ERROR_HOTKEY_NOT_REGISTERED";

			equal 1420 : return "ERROR_WINDOW_NOT_DIALOG";

			equal 1421 : return "ERROR_CONTROL_ID_NOT_FOUND";

			equal 1422 : return "ERROR_INVALID_COMBOBOX_MESSAGE";

			equal 1423 : return "ERROR_WINDOW_NOT_COMBOBOX";

			equal 1424 : return "ERROR_INVALID_EDIT_HEIGHT";

			equal 1425 : return "ERROR_DC_NOT_FOUND";

			equal 1426 : return "ERROR_INVALID_HOOK_FILTER";

			equal 1427 : return "ERROR_INVALID_FILTER_PROC";

			equal 1428 : return "ERROR_HOOK_NEEDS_HMOD";

			equal 1429 : return "ERROR_GLOBAL_ONLY_HOOK";

			equal 1430 : return "ERROR_JOURNAL_HOOK_SET";

			equal 1431 : return "ERROR_HOOK_NOT_INSTALLED";

			equal 1432 : return "ERROR_INVALID_LB_MESSAGE";

			equal 1433 : return "ERROR_SETCOUNT_ON_BAD_LB";

			equal 1434 : return "ERROR_LB_WITHOUT_TABSTOPS";

			equal 1435 : return "ERROR_DESTROY_OBJECT_OF_OTHER_THREAD";

			equal 1436 : return "ERROR_CHILD_WINDOW_MENU";

			equal 1437 : return "ERROR_NO_SYSTEM_MENU";

			equal 1438 : return "ERROR_INVALID_MSGBOX_STYLE";

			equal 1439 : return "ERROR_INVALID_SPI_VALUE";

			equal 1440 : return "ERROR_SCREEN_ALREADY_LOCKED";

			equal 1441 : return "ERROR_HWNDS_HAVE_DIFF_PARENT";

			equal 1442 : return "ERROR_NOT_CHILD_WINDOW";

			equal 1443 : return "ERROR_INVALID_GW_COMMAND";

			equal 1444 : return "ERROR_INVALID_THREAD_ID";

			equal 1445 : return "ERROR_NON_MDICHILD_WINDOW";

			equal 1446 : return "ERROR_POPUP_ALREADY_ACTIVE";

			equal 1447 : return "ERROR_NO_SCROLLBARS";

			equal 1448 : return "ERROR_INVALID_SCROLLBAR_RANGE";

			equal 1449 : return "ERROR_INVALID_SHOWWIN_COMMAND";

			equal 1450 : return "ERROR_NO_SYSTEM_RESOURCES";

			equal 1451 : return "ERROR_NONPAGED_SYSTEM_RESOURCES";

			equal 1452 : return "ERROR_PAGED_SYSTEM_RESOURCES";

			equal 1453 : return "ERROR_WORKING_SET_QUOTA";

			equal 1454 : return "ERROR_PAGEFILE_QUOTA";

			equal 1455 : return "ERROR_COMMITMENT_LIMIT";

			equal 1456 : return "ERROR_MENU_ITEM_NOT_FOUND";

			equal 1457 : return "ERROR_INVALID_KEYBOARD_HANDLE";

			equal 1458 : return "ERROR_HOOK_TYPE_NOT_ALLOWED";

			equal 1459 : return "ERROR_REQUIRES_INTERACTIVE_WINDOWSTATION";

			equal 1460 : return "ERROR_TIMEOUT";

			equal 1461 : return "ERROR_INVALID_MONITOR_HANDLE";

			equal 1462 : return "ERROR_INCORRECT_SIZE";

			equal 1463 : return "ERROR_SYMLINK_CLASS_DISABLED";

			equal 1464 : return "ERROR_SYMLINK_NOT_SUPPORTED";

			equal 1465 : return "ERROR_XML_PARSE_ERROR";

			equal 1466 : return "ERROR_XMLDSIG_ERROR";

			equal 1467 : return "ERROR_RESTART_APPLICATION";

			equal 1468 : return "ERROR_WRONG_COMPARTMENT";

			equal 1469 : return "ERROR_AUTHIP_FAILURE";

			equal 1470 : return "ERROR_NO_NVRAM_RESOURCES";

			equal 1471 : return "ERROR_NOT_GUI_PROCESS";

			equal 1500 : return "ERROR_EVENTLOG_FILE_CORRUPT";

			equal 1501 : return "ERROR_EVENTLOG_CANT_START";

			equal 1502 : return "ERROR_LOG_FILE_FULL";

			equal 1503 : return "ERROR_EVENTLOG_FILE_CHANGED";

			equal 1550 : return "ERROR_INVALID_TASK_NAME";

			equal 1551 : return "ERROR_INVALID_TASK_INDEX";

			equal 1552 : return "ERROR_THREAD_ALREADY_IN_TASK";

			equal 1601 : return "ERROR_INSTALL_SERVICE_FAILURE";

			equal 1602 : return "ERROR_INSTALL_USEREXIT";

			equal 1603 : return "ERROR_INSTALL_FAILURE";

			equal 1604 : return "ERROR_INSTALL_SUSPEND";

			equal 1605 : return "ERROR_UNKNOWN_PRODUCT";

			equal 1606 : return "ERROR_UNKNOWN_FEATURE";

			equal 1607 : return "ERROR_UNKNOWN_COMPONENT";

			equal 1608 : return "ERROR_UNKNOWN_PROPERTY";

			equal 1609 : return "ERROR_INVALID_HANDLE_STATE";

			equal 1610 : return "ERROR_BAD_CONFIGURATION";

			equal 1611 : return "ERROR_INDEX_ABSENT";

			equal 1612 : return "ERROR_INSTALL_SOURCE_ABSENT";

			equal 1613 : return "ERROR_INSTALL_PACKAGE_VERSION";

			equal 1614 : return "ERROR_PRODUCT_UNINSTALLED";

			equal 1615 : return "ERROR_BAD_QUERY_SYNTAX";

			equal 1616 : return "ERROR_INVALID_FIELD";

			equal 1617 : return "ERROR_DEVICE_REMOVED";

			equal 1618 : return "ERROR_INSTALL_ALREADY_RUNNING";

			equal 1619 : return "ERROR_INSTALL_PACKAGE_OPEN_FAILED";

			equal 1620 : return "ERROR_INSTALL_PACKAGE_INVALID";

			equal 1621 : return "ERROR_INSTALL_UI_FAILURE";

			equal 1622 : return "ERROR_INSTALL_LOG_FAILURE";

			equal 1623 : return "ERROR_INSTALL_LANGUAGE_UNSUPPORTED";

			equal 1624 : return "ERROR_INSTALL_TRANSFORM_FAILURE";

			equal 1625 : return "ERROR_INSTALL_PACKAGE_REJECTED";

			equal 1626 : return "ERROR_FUNCTION_NOT_CALLED";

			equal 1627 : return "ERROR_FUNCTION_FAILED";

			equal 1628 : return "ERROR_INVALID_TABLE";

			equal 1629 : return "ERROR_DATATYPE_MISMATCH";

			equal 1630 : return "ERROR_UNSUPPORTED_TYPE";

			equal 1631 : return "ERROR_CREATE_FAILED";

			equal 1632 : return "ERROR_INSTALL_TEMP_UNWRITABLE";

			equal 1633 : return "ERROR_INSTALL_PLATFORM_UNSUPPORTED";

			equal 1634 : return "ERROR_INSTALL_NOTUSED";

			equal 1635 : return "ERROR_PATCH_PACKAGE_OPEN_FAILED";

			equal 1636 : return "ERROR_PATCH_PACKAGE_INVALID";

			equal 1637 : return "ERROR_PATCH_PACKAGE_UNSUPPORTED";

			equal 1638 : return "ERROR_PRODUCT_VERSION";

			equal 1639 : return "ERROR_INVALID_COMMAND_LINE";

			equal 1640 : return "ERROR_INSTALL_REMOTE_DISALLOWED";

			equal 1641 : return "ERROR_SUCCESS_REBOOT_INITIATED";

			equal 1642 : return "ERROR_PATCH_TARGET_NOT_FOUND";

			equal 1643 : return "ERROR_PATCH_PACKAGE_REJECTED";

			equal 1644 : return "ERROR_INSTALL_TRANSFORM_REJECTED";

			equal 1645 : return "ERROR_INSTALL_REMOTE_PROHIBITED";

			equal 1646 : return "ERROR_PATCH_REMOVAL_UNSUPPORTED";

			equal 1647 : return "ERROR_UNKNOWN_PATCH";

			equal 1648 : return "ERROR_PATCH_NO_SEQUENCE";

			equal 1649 : return "ERROR_PATCH_REMOVAL_DISALLOWED";

			equal 1650 : return "ERROR_INVALID_PATCH_XML";

			equal 1651 : return "ERROR_PATCH_MANAGED_ADVERTISED_PRODUCT";

			equal 1652 : return "ERROR_INSTALL_SERVICE_SAFEBOOT";

			equal 1653 : return "ERROR_FAIL_FAST_EXCEPTION";

			equal 1654 : return "ERROR_INSTALL_REJECTED";

			//------------------------------------------------------------------------

			equal 1700 : return "RPC_S_INVALID_STRING_BINDING";

			equal 1701 : return "RPC_S_WRONG_KIND_OF_BINDING";

			equal 1702 : return "RPC_S_INVALID_BINDING";

			equal 1703 : return "RPC_S_PROTSEQ_NOT_SUPPORTED";

			equal 1704 : return "RPC_S_INVALID_RPC_PROTSEQ";

			equal 1705 : return "RPC_S_INVALID_STRING_UUID";

			equal 1706 : return "RPC_S_INVALID_ENDPOINT_FORMAT";

			equal 1707 : return "RPC_S_INVALID_NET_ADDR";

			equal 1708 : return "RPC_S_NO_ENDPOINT_FOUND";

			equal 1709 : return "RPC_S_INVALID_TIMEOUT";

			equal 1710 : return "RPC_S_OBJECT_NOT_FOUND";

			equal 1711 : return "RPC_S_ALREADY_REGISTERED";

			equal 1712 : return "RPC_S_TYPE_ALREADY_REGISTERED";

			equal 1713 : return "RPC_S_ALREADY_LISTENING";

			equal 1714 : return "RPC_S_NO_PROTSEQS_REGISTERED";

			equal 1715 : return "RPC_S_NOT_LISTENING";

			equal 1716 : return "RPC_S_UNKNOWN_MGR_TYPE";

			equal 1717 : return "RPC_S_UNKNOWN_IF";

			equal 1718 : return "RPC_S_NO_BINDINGS";

			equal 1719 : return "RPC_S_NO_PROTSEQS";

			equal 1720 : return "RPC_S_CANT_CREATE_ENDPOINT";

			equal 1721 : return "RPC_S_OUT_OF_RESOURCES";

			equal 1722 : return "RPC_S_SERVER_UNAVAILABLE";

			equal 1723 : return "RPC_S_SERVER_TOO_BUSY";

			equal 1724 : return "RPC_S_INVALID_NETWORK_OPTIONS";

			equal 1725 : return "RPC_S_NO_CALL_ACTIVE";

			equal 1726 : return "RPC_S_CALL_FAILED";

			equal 1727 : return "RPC_S_CALL_FAILED_DNE";

			equal 1728 : return "RPC_S_PROTOCOL_ERROR";

			equal 1729 : return "RPC_S_PROXY_ACCESS_DENIED";

			equal 1730 : return "RPC_S_UNSUPPORTED_TRANS_SYN";

			equal 1732 : return "RPC_S_UNSUPPORTED_TYPE";

			equal 1733 : return "RPC_S_INVALID_TAG";

			equal 1734 : return "RPC_S_INVALID_BOUND";

			equal 1735 : return "RPC_S_NO_ENTRY_NAME";

			equal 1736 : return "RPC_S_INVALID_NAME_SYNTAX";

			equal 1737 : return "RPC_S_UNSUPPORTED_NAME_SYNTAX";

			equal 1739 : return "RPC_S_UUID_NO_ADDRESS";

			equal 1740 : return "RPC_S_DUPLICATE_ENDPOINT";

			equal 1741 : return "RPC_S_UNKNOWN_AUTHN_TYPE";

			equal 1742 : return "RPC_S_MAX_CALLS_TOO_SMALL";

			equal 1743 : return "RPC_S_STRING_TOO_LONG";

			equal 1744 : return "RPC_S_PROTSEQ_NOT_FOUND";

			equal 1745 : return "RPC_S_PROCNUM_OUT_OF_RANGE";

			equal 1746 : return "RPC_S_BINDING_HAS_NO_AUTH";

			equal 1747 : return "RPC_S_UNKNOWN_AUTHN_SERVICE";

			equal 1748 : return "RPC_S_UNKNOWN_AUTHN_LEVEL";

			equal 1749 : return "RPC_S_INVALID_AUTH_IDENTITY";

			equal 1750 : return "RPC_S_UNKNOWN_AUTHZ_SERVICE";

			equal 1751 : return "EPT_S_INVALID_ENTRY";

			equal 1752 : return "EPT_S_CANT_PERFORM_OP";

			equal 1753 : return "EPT_S_NOT_REGISTERED";

			equal 1754 : return "RPC_S_NOTHING_TO_EXPORT";

			equal 1755 : return "RPC_S_INCOMPLETE_NAME";

			equal 1756 : return "RPC_S_INVALID_VERS_OPTION";

			equal 1757 : return "RPC_S_NO_MORE_MEMBERS";

			equal 1758 : return "RPC_S_NOT_ALL_OBJS_UNEXPORTED";

			equal 1759 : return "RPC_S_INTERFACE_NOT_FOUND";

			equal 1760 : return "RPC_S_ENTRY_ALREADY_EXISTS";

			equal 1761 : return "RPC_S_ENTRY_NOT_FOUND";

			equal 1762 : return "RPC_S_NAME_SERVICE_UNAVAILABLE";

			equal 1763 : return "RPC_S_INVALID_NAF_ID";

			equal 1764 : return "RPC_S_CANNOT_SUPPORT";

			equal 1765 : return "RPC_S_NO_CONTEXT_AVAILABLE";

			equal 1766 : return "RPC_S_INTERNAL_ERROR";

			equal 1767 : return "RPC_S_ZERO_DIVIDE";

			equal 1768 : return "RPC_S_ADDRESS_ERROR";

			equal 1769 : return "RPC_S_FP_DIV_ZERO";

			equal 1770 : return "RPC_S_FP_UNDERFLOW";

			equal 1771 : return "RPC_S_FP_OVERFLOW";

			equal 1772 : return "RPC_X_NO_MORE_ENTRIES";

			equal 1773 : return "RPC_X_SS_CHAR_TRANS_OPEN_FAIL";

			equal 1774 : return "RPC_X_SS_CHAR_TRANS_SHORT_FILE";

			equal 1775 : return "RPC_X_SS_IN_NULL_CONTEXT";

			equal 1777 : return "RPC_X_SS_CONTEXT_DAMAGED";

			equal 1778 : return "RPC_X_SS_HANDLES_MISMATCH";

			equal 1779 : return "RPC_X_SS_CANNOT_GET_CALL_HANDLE";

			equal 1780 : return "RPC_X_NULL_REF_POINTER";

			equal 1781 : return "RPC_X_ENUM_VALUE_OUT_OF_RANGE";

			equal 1782 : return "RPC_X_BYTE_COUNT_TOO_SMALL";

			equal 1783 : return "RPC_X_BAD_STUB_DATA";

			equal 1784 : return "ERROR_INVALID_USER_BUFFER";

			equal 1785 : return "ERROR_UNRECOGNIZED_MEDIA";

			equal 1786 : return "ERROR_NO_TRUST_LSA_SECRET";

			equal 1787 : return "ERROR_NO_TRUST_SAM_ACCOUNT";

			equal 1788 : return "ERROR_TRUSTED_DOMAIN_FAILURE";

			equal 1789 : return "ERROR_TRUSTED_RELATIONSHIP_FAILURE";

			equal 1790 : return "ERROR_TRUST_FAILURE";

			equal 1791 : return "RPC_S_CALL_IN_PROGRESS";

			equal 1792 : return "ERROR_NETLOGON_NOT_STARTED";

			equal 1793 : return "ERROR_ACCOUNT_EXPIRED";

			equal 1794 : return "ERROR_REDIRECTOR_HAS_OPEN_HANDLES";

			equal 1795 : return "ERROR_PRINTER_DRIVER_ALREADY_INSTALLED";

			equal 1796 : return "ERROR_UNKNOWN_PORT";

			equal 1797 : return "ERROR_UNKNOWN_PRINTER_DRIVER";

			equal 1798 : return "ERROR_UNKNOWN_PRINTPROCESSOR";

			equal 1799 : return "ERROR_INVALID_SEPARATOR_FILE";

			equal 1800 : return "ERROR_INVALID_PRIORITY";

			equal 1801 : return "ERROR_INVALID_PRINTER_NAME";

			equal 1802 : return "ERROR_PRINTER_ALREADY_EXISTS";

			equal 1803 : return "ERROR_INVALID_PRINTER_COMMAND";

			equal 1804 : return "ERROR_INVALID_DATATYPE";

			equal 1805 : return "ERROR_INVALID_ENVIRONMENT";

			equal 1806 : return "RPC_S_NO_MORE_BINDINGS";

			equal 1807 : return "ERROR_NOLOGON_INTERDOMAIN_TRUST_ACCOUNT";

			equal 1808 : return "ERROR_NOLOGON_WORKSTATION_TRUST_ACCOUNT";

			equal 1809 : return "ERROR_NOLOGON_SERVER_TRUST_ACCOUNT";

			equal 1810 : return "ERROR_DOMAIN_TRUST_INCONSISTENT";

			equal 1811 : return "ERROR_SERVER_HAS_OPEN_HANDLES";

			equal 1812 : return "ERROR_RESOURCE_DATA_NOT_FOUND";

			equal 1813 : return "ERROR_RESOURCE_TYPE_NOT_FOUND";

			equal 1814 : return "ERROR_RESOURCE_NAME_NOT_FOUND";

			equal 1815 : return "ERROR_RESOURCE_LANG_NOT_FOUND";

			equal 1816 : return "ERROR_NOT_ENOUGH_QUOTA";

			equal 1817 : return "RPC_S_NO_INTERFACES";

			equal 1818 : return "RPC_S_CALL_CANCELLED";

			equal 1819 : return "RPC_S_BINDING_INCOMPLETE";

			equal 1820 : return "RPC_S_COMM_FAILURE";

			equal 1821 : return "RPC_S_UNSUPPORTED_AUTHN_LEVEL";

			equal 1822 : return "RPC_S_NO_PRINC_NAME";

			equal 1823 : return "RPC_S_NOT_RPC_ERROR";

			equal 1824 : return "RPC_S_UUID_LOCAL_ONLY";

			equal 1825 : return "RPC_S_SEC_PKG_ERROR";

			equal 1826 : return "RPC_S_NOT_CANCELLED";

			equal 1827 : return "RPC_X_INVALID_ES_ACTION";

			equal 1828 : return "RPC_X_WRONG_ES_VERSION";

			equal 1829 : return "RPC_X_WRONG_STUB_VERSION";

			equal 1830 : return "RPC_X_INVALID_PIPE_OBJECT";

			equal 1831 : return "RPC_X_WRONG_PIPE_ORDER";

			equal 1832 : return "RPC_X_WRONG_PIPE_VERSION";

			equal 1833 : return "RPC_S_COOKIE_AUTH_FAILED";

			equal 1898 : return "RPC_S_GROUP_MEMBER_NOT_FOUND";

			equal 1899 : return "EPT_S_CANT_CREATE";

			equal 1900 : return "RPC_S_INVALID_OBJECT";

			equal 1901 : return "ERROR_INVALID_TIME";

			equal 1902 : return "ERROR_INVALID_FORM_NAME";

			equal 1903 : return "ERROR_INVALID_FORM_SIZE";

			equal 1904 : return "ERROR_ALREADY_WAITING";

			equal 1905 : return "ERROR_PRINTER_DELETED";

			equal 1906 : return "ERROR_INVALID_PRINTER_STATE";

			equal 1907 : return "ERROR_PASSWORD_MUST_CHANGE";

			equal 1908 : return "ERROR_DOMAIN_CONTROLLER_NOT_FOUND";

			equal 1909 : return "ERROR_ACCOUNT_LOCKED_OUT";

			equal 1910 : return "OR_INVALID_OXID";

			equal 1911 : return "OR_INVALID_OID";

			equal 1912 : return "OR_INVALID_SET";

			equal 1913 : return "RPC_S_SEND_INCOMPLETE";

			equal 1914 : return "RPC_S_INVALID_ASYNC_HANDLE";

			equal 1915 : return "RPC_S_INVALID_ASYNC_CALL";

			equal 1916 : return "RPC_X_PIPE_CLOSED";

			equal 1917 : return "RPC_X_PIPE_DISCIPLINE_ERROR";

			equal 1918 : return "RPC_X_PIPE_EMPTY";

			equal 1919 : return "ERROR_NO_SITENAME";

			equal 1920 : return "ERROR_CANT_ACCESS_FILE";

			equal 1921 : return "ERROR_CANT_RESOLVE_FILENAME";

			equal 1922 : return "RPC_S_ENTRY_TYPE_MISMATCH";

			equal 1923 : return "RPC_S_NOT_ALL_OBJS_EXPORTED";

			equal 1924 : return "RPC_S_INTERFACE_NOT_EXPORTED";

			equal 1925 : return "RPC_S_PROFILE_NOT_ADDED";

			equal 1926 : return "RPC_S_PRF_ELT_NOT_ADDED";

			equal 1927 : return "RPC_S_PRF_ELT_NOT_REMOVED";

			equal 1928 : return "RPC_S_GRP_ELT_NOT_ADDED";

			equal 1929 : return "RPC_S_GRP_ELT_NOT_REMOVED";

			equal 1930 : return "ERROR_KM_DRIVER_BLOCKED";

			equal 1931 : return "ERROR_CONTEXT_EXPIRED";

			equal 1932 : return "ERROR_PER_USER_TRUST_QUOTA_EXCEEDED";

			equal 1933 : return "ERROR_ALL_USER_TRUST_QUOTA_EXCEEDED";

			equal 1934 : return "ERROR_USER_DELETE_TRUST_QUOTA_EXCEEDED";

			equal 1935 : return "ERROR_AUTHENTICATION_FIREWALL_FAILED";

			equal 1936 : return "ERROR_REMOTE_PRINT_CONNECTIONS_BLOCKED";

			equal 1937 : return "ERROR_NTLM_BLOCKED";

			equal 1938 : return "ERROR_PASSWORD_CHANGE_REQUIRED";

			equal 2000 : return "ERROR_INVALID_PIXEL_FORMAT";

			equal 2001 : return "ERROR_BAD_DRIVER";

			equal 2002 : return "ERROR_INVALID_WINDOW_STYLE";

			equal 2003 : return "ERROR_METAFILE_NOT_SUPPORTED";

			equal 2004 : return "ERROR_TRANSFORM_NOT_SUPPORTED";

			equal 2005 : return "ERROR_CLIPPING_NOT_SUPPORTED";

			equal 2010 : return "ERROR_INVALID_CMM";

			equal 2011 : return "ERROR_INVALID_PROFILE";

			equal 2012 : return "ERROR_TAG_NOT_FOUND";

			equal 2013 : return "ERROR_TAG_NOT_PRESENT";

			equal 2014 : return "ERROR_DUPLICATE_TAG";

			equal 2015 : return "ERROR_PROFILE_NOT_ASSOCIATED_WITH_DEVICE";

			equal 2016 : return "ERROR_PROFILE_NOT_FOUND";

			equal 2017 : return "ERROR_INVALID_COLORSPACE";

			equal 2018 : return "ERROR_ICM_NOT_ENABLED";

			equal 2019 : return "ERROR_DELETING_ICM_XFORM";

			equal 2020 : return "ERROR_INVALID_TRANSFORM";

			equal 2021 : return "ERROR_COLORSPACE_MISMATCH";

			equal 2022 : return "ERROR_INVALID_COLORINDEX";

			equal 2023 : return "ERROR_PROFILE_DOES_NOT_MATCH_DEVICE";

			equal 2108 : return "ERROR_CONNECTED_OTHER_PASSWORD";

			equal 2109 : return "ERROR_CONNECTED_OTHER_PASSWORD_DEFAULT";

			equal 2202 : return "ERROR_BAD_USERNAME";

			equal 2250 : return "ERROR_NOT_CONNECTED";

			equal 2401 : return "ERROR_OPEN_FILES";

			equal 2402 : return "ERROR_ACTIVE_CONNECTIONS";

			equal 2404 : return "ERROR_DEVICE_IN_USE";

			equal 3000 : return "ERROR_UNKNOWN_PRINT_MONITOR";

			equal 3001 : return "ERROR_PRINTER_DRIVER_IN_USE";

			equal 3002 : return "ERROR_SPOOL_FILE_NOT_FOUND";

			equal 3003 : return "ERROR_SPL_NO_STARTDOC";

			equal 3004 : return "ERROR_SPL_NO_ADDJOB";

			equal 3005 : return "ERROR_PRINT_PROCESSOR_ALREADY_INSTALLED";

			equal 3006 : return "ERROR_PRINT_MONITOR_ALREADY_INSTALLED";

			equal 3007 : return "ERROR_INVALID_PRINT_MONITOR";

			equal 3008 : return "ERROR_PRINT_MONITOR_IN_USE";

			equal 3009 : return "ERROR_PRINTER_HAS_JOBS_QUEUED";

			equal 3010 : return "ERROR_SUCCESS_REBOOT_REQUIRED";

			equal 3011 : return "ERROR_SUCCESS_RESTART_REQUIRED";

			equal 3012 : return "ERROR_PRINTER_NOT_FOUND";

			equal 3013 : return "ERROR_PRINTER_DRIVER_WARNED";

			equal 3014 : return "ERROR_PRINTER_DRIVER_BLOCKED";

			equal 3015 : return "ERROR_PRINTER_DRIVER_PACKAGE_IN_USE";

			equal 3016 : return "ERROR_CORE_DRIVER_PACKAGE_NOT_FOUND";

			equal 3017 : return "ERROR_FAIL_REBOOT_REQUIRED";

			equal 3018 : return "ERROR_FAIL_REBOOT_INITIATED";

			equal 3019 : return "ERROR_PRINTER_DRIVER_DOWNLOAD_NEEDED";

			equal 3020 : return "ERROR_PRINT_JOB_RESTART_REQUIRED";

			equal 3021 : return "ERROR_INVALID_PRINTER_DRIVER_MANIFEST";

			equal 3022 : return "ERROR_PRINTER_NOT_SHAREABLE";

			equal 3050 : return "ERROR_REQUEST_PAUSED";

			equal 3950 : return "ERROR_IO_REISSUE_AS_CACHED";

			//------------------------------------------------------------------------

			equal 4000 : return "ERROR_WINS_INTERNAL";

			equal 4001 : return "ERROR_CAN_NOT_DEL_LOCAL_WINS";

			equal 4002 : return "ERROR_STATIC_INIT";

			equal 4003 : return "ERROR_INC_BACKUP";

			equal 4004 : return "ERROR_FULL_BACKUP";

			equal 4005 : return "ERROR_REC_NON_EXISTENT";

			equal 4006 : return "ERROR_RPL_NOT_ALLOWED";

			equal 4050 : return "PEERDIST_ERROR_CONTENTINFO_VERSION_UNSUPPORTED";

			equal 4051 : return "PEERDIST_ERROR_CANNOT_PARSE_CONTENTINFO";

			equal 4052 : return "PEERDIST_ERROR_MISSING_DATA";

			equal 4053 : return "PEERDIST_ERROR_NO_MORE";

			equal 4054 : return "PEERDIST_ERROR_NOT_INITIALIZED";

			equal 4055 : return "PEERDIST_ERROR_ALREADY_INITIALIZED";

			equal 4056 : return "PEERDIST_ERROR_SHUTDOWN_IN_PROGRESS";

			equal 4057 : return "PEERDIST_ERROR_INVALIDATED";

			equal 4058 : return "PEERDIST_ERROR_ALREADY_EXISTS";

			equal 4059 : return "PEERDIST_ERROR_OPERATION_NOTFOUND";

			equal 4060 : return "PEERDIST_ERROR_ALREADY_COMPLETED";

			equal 4061 : return "PEERDIST_ERROR_OUT_OF_BOUNDS";

			equal 4062 : return "PEERDIST_ERROR_VERSION_UNSUPPORTED";

			equal 4063 : return "PEERDIST_ERROR_INVALID_CONFIGURATION";

			equal 4064 : return "PEERDIST_ERROR_NOT_LICENSED";

			equal 4065 : return "PEERDIST_ERROR_SERVICE_UNAVAILABLE";

			equal 4066 : return "PEERDIST_ERROR_TRUST_FAILURE";

			equal 4100 : return "ERROR_DHCP_ADDRESS_CONFLICT";

			equal 4200 : return "ERROR_WMI_GUID_NOT_FOUND";

			equal 4201 : return "ERROR_WMI_INSTANCE_NOT_FOUND";

			equal 4202 : return "ERROR_WMI_ITEMID_NOT_FOUND";

			equal 4203 : return "ERROR_WMI_TRY_AGAIN";

			equal 4204 : return "ERROR_WMI_DP_NOT_FOUND";

			equal 4205 : return "ERROR_WMI_UNRESOLVED_INSTANCE_REF";

			equal 4206 : return "ERROR_WMI_ALREADY_ENABLED";

			equal 4207 : return "ERROR_WMI_GUID_DISCONNECTED";

			equal 4208 : return "ERROR_WMI_SERVER_UNAVAILABLE";

			equal 4209 : return "ERROR_WMI_DP_FAILED";

			equal 4210 : return "ERROR_WMI_INVALID_MOF";

			equal 4211 : return "ERROR_WMI_INVALID_REGINFO";

			equal 4212 : return "ERROR_WMI_ALREADY_DISABLED";

			equal 4213 : return "ERROR_WMI_READ_ONLY";

			equal 4214 : return "ERROR_WMI_SET_FAILURE";

			equal 4250 : return "ERROR_NOT_APPCONTAINER";

			equal 4251 : return "ERROR_APPCONTAINER_REQUIRED";

			equal 4252 : return "ERROR_NOT_SUPPORTED_IN_APPCONTAINER";

			equal 4253 : return "ERROR_INVALID_PACKAGE_SID_LENGTH";

			equal 4300 : return "ERROR_INVALID_MEDIA";

			equal 4301 : return "ERROR_INVALID_LIBRARY";

			equal 4302 : return "ERROR_INVALID_MEDIA_POOL";

			equal 4303 : return "ERROR_DRIVE_MEDIA_MISMATCH";

			equal 4304 : return "ERROR_MEDIA_OFFLINE";

			equal 4305 : return "ERROR_LIBRARY_OFFLINE";

			equal 4306 : return "ERROR_EMPTY";

			equal 4307 : return "ERROR_NOT_EMPTY";

			equal 4308 : return "ERROR_MEDIA_UNAVAILABLE";

			equal 4309 : return "ERROR_RESOURCE_DISABLED";

			equal 4310 : return "ERROR_INVALID_CLEANER";

			equal 4311 : return "ERROR_UNABLE_TO_CLEAN";

			equal 4312 : return "ERROR_OBJECT_NOT_FOUND";

			equal 4313 : return "ERROR_DATABASE_FAILURE";

			equal 4314 : return "ERROR_DATABASE_FULL";

			equal 4315 : return "ERROR_MEDIA_INCOMPATIBLE";

			equal 4316 : return "ERROR_RESOURCE_NOT_PRESENT";

			equal 4317 : return "ERROR_INVALID_OPERATION";

			equal 4318 : return "ERROR_MEDIA_NOT_AVAILABLE";

			equal 4319 : return "ERROR_DEVICE_NOT_AVAILABLE";

			equal 4320 : return "ERROR_REQUEST_REFUSED";

			equal 4321 : return "ERROR_INVALID_DRIVE_OBJECT";

			equal 4322 : return "ERROR_LIBRARY_FULL";

			equal 4323 : return "ERROR_MEDIUM_NOT_ACCESSIBLE";

			equal 4324 : return "ERROR_UNABLE_TO_LOAD_MEDIUM";

			equal 4325 : return "ERROR_UNABLE_TO_INVENTORY_DRIVE";

			equal 4326 : return "ERROR_UNABLE_TO_INVENTORY_SLOT";

			equal 4327 : return "ERROR_UNABLE_TO_INVENTORY_TRANSPORT";

			equal 4328 : return "ERROR_TRANSPORT_FULL";

			equal 4329 : return "ERROR_CONTROLLING_IEPORT";

			equal 4330 : return "ERROR_UNABLE_TO_EJECT_MOUNTED_MEDIA";

			equal 4331 : return "ERROR_CLEANER_SLOT_SET";

			equal 4332 : return "ERROR_CLEANER_SLOT_NOT_SET";

			equal 4333 : return "ERROR_CLEANER_CARTRIDGE_SPENT";

			equal 4334 : return "ERROR_UNEXPECTED_OMID";

			equal 4335 : return "ERROR_CANT_DELETE_LAST_ITEM";

			equal 4336 : return "ERROR_MESSAGE_EXCEEDS_MAX_SIZE";

			equal 4337 : return "ERROR_VOLUME_CONTAINS_SYS_FILES";

			equal 4338 : return "ERROR_INDIGENOUS_TYPE";

			equal 4339 : return "ERROR_NO_SUPPORTING_DRIVES";

			equal 4340 : return "ERROR_CLEANER_CARTRIDGE_INSTALLED";

			equal 4341 : return "ERROR_IEPORT_FULL";

			equal 4350 : return "ERROR_FILE_OFFLINE";

			equal 4351 : return "ERROR_REMOTE_STORAGE_NOT_ACTIVE";

			equal 4352 : return "ERROR_REMOTE_STORAGE_MEDIA_ERROR";

			equal 4390 : return "ERROR_NOT_A_REPARSE_POINT";

			equal 4391 : return "ERROR_REPARSE_ATTRIBUTE_CONFLICT";

			equal 4392 : return "ERROR_INVALID_REPARSE_DATA";

			equal 4393 : return "ERROR_REPARSE_TAG_INVALID";

			equal 4394 : return "ERROR_REPARSE_TAG_MISMATCH";

			equal 4400 : return "ERROR_APP_DATA_NOT_FOUND";

			equal 4401 : return "ERROR_APP_DATA_EXPIRED";

			equal 4402 : return "ERROR_APP_DATA_CORRUPT";

			equal 4403 : return "ERROR_APP_DATA_LIMIT_EXCEEDED";

			equal 4404 : return "ERROR_APP_DATA_REBOOT_REQUIRED";

			equal 4420 : return "ERROR_SECUREBOOT_ROLLBACK_DETECTED";

			equal 4421 : return "ERROR_SECUREBOOT_POLICY_VIOLATION";

			equal 4422 : return "ERROR_SECUREBOOT_INVALID_POLICY";

			equal 4423 : return "ERROR_SECUREBOOT_POLICY_PUBLISHER_NOT_FOUND";

			equal 4424 : return "ERROR_SECUREBOOT_POLICY_NOT_SIGNED";

			equal 4425 : return "ERROR_SECUREBOOT_NOT_ENABLED";

			equal 4426 : return "ERROR_SECUREBOOT_FILE_REPLACED";

			equal 4440 : return "ERROR_OFFLOAD_READ_FLT_NOT_SUPPORTED";

			equal 4441 : return "ERROR_OFFLOAD_WRITE_FLT_NOT_SUPPORTED";

			equal 4442 : return "ERROR_OFFLOAD_READ_FILE_NOT_SUPPORTED";

			equal 4443 : return "ERROR_OFFLOAD_WRITE_FILE_NOT_SUPPORTED";

			equal 4500 : return "ERROR_VOLUME_NOT_SIS_ENABLED";

			equal 5001 : return "ERROR_DEPENDENT_RESOURCE_EXISTS";

			equal 5002 : return "ERROR_DEPENDENCY_NOT_FOUND";

			equal 5003 : return "ERROR_DEPENDENCY_ALREADY_EXISTS";

			equal 5004 : return "ERROR_RESOURCE_NOT_ONLINE";

			equal 5005 : return "ERROR_HOST_NODE_NOT_AVAILABLE";

			equal 5006 : return "ERROR_RESOURCE_NOT_AVAILABLE";

			equal 5007 : return "ERROR_RESOURCE_NOT_FOUND";

			equal 5008 : return "ERROR_SHUTDOWN_CLUSTER";

			equal 5009 : return "ERROR_CANT_EVICT_ACTIVE_NODE";

			equal 5010 : return "ERROR_OBJECT_ALREADY_EXISTS";

			equal 5011 : return "ERROR_OBJECT_IN_LIST";

			equal 5012 : return "ERROR_GROUP_NOT_AVAILABLE";

			equal 5013 : return "ERROR_GROUP_NOT_FOUND";

			equal 5014 : return "ERROR_GROUP_NOT_ONLINE";

			equal 5015 : return "ERROR_HOST_NODE_NOT_RESOURCE_OWNER";

			equal 5016 : return "ERROR_HOST_NODE_NOT_GROUP_OWNER";

			equal 5017 : return "ERROR_RESMON_CREATE_FAILED";

			equal 5018 : return "ERROR_RESMON_ONLINE_FAILED";

			equal 5019 : return "ERROR_RESOURCE_ONLINE";

			equal 5020 : return "ERROR_QUORUM_RESOURCE";

			equal 5021 : return "ERROR_NOT_QUORUM_CAPABLE";

			equal 5022 : return "ERROR_CLUSTER_SHUTTING_DOWN";

			equal 5023 : return "ERROR_INVALID_STATE";

			equal 5024 : return "ERROR_RESOURCE_PROPERTIES_STORED";

			equal 5025 : return "ERROR_NOT_QUORUM_CLASS";

			equal 5026 : return "ERROR_CORE_RESOURCE";

			equal 5027 : return "ERROR_QUORUM_RESOURCE_ONLINE_FAILED";

			equal 5028 : return "ERROR_QUORUMLOG_OPEN_FAILED";

			equal 5029 : return "ERROR_CLUSTERLOG_CORRUPT";

			equal 5030 : return "ERROR_CLUSTERLOG_RECORD_EXCEEDS_MAXSIZE";

			equal 5031 : return "ERROR_CLUSTERLOG_EXCEEDS_MAXSIZE";

			equal 5032 : return "ERROR_CLUSTERLOG_CHKPOINT_NOT_FOUND";

			equal 5033 : return "ERROR_CLUSTERLOG_NOT_ENOUGH_SPACE";

			equal 5034 : return "ERROR_QUORUM_OWNER_ALIVE";

			equal 5035 : return "ERROR_NETWORK_NOT_AVAILABLE";

			equal 5036 : return "ERROR_NODE_NOT_AVAILABLE";

			equal 5037 : return "ERROR_ALL_NODES_NOT_AVAILABLE";

			equal 5038 : return "ERROR_RESOURCE_FAILED";

			equal 5039 : return "ERROR_CLUSTER_INVALID_NODE";

			equal 5040 : return "ERROR_CLUSTER_NODE_EXISTS";

			equal 5041 : return "ERROR_CLUSTER_JOIN_IN_PROGRESS";

			equal 5042 : return "ERROR_CLUSTER_NODE_NOT_FOUND";

			equal 5043 : return "ERROR_CLUSTER_LOCAL_NODE_NOT_FOUND";

			equal 5044 : return "ERROR_CLUSTER_NETWORK_EXISTS";

			equal 5045 : return "ERROR_CLUSTER_NETWORK_NOT_FOUND";

			equal 5046 : return "ERROR_CLUSTER_NETINTERFACE_EXISTS";

			equal 5047 : return "ERROR_CLUSTER_NETINTERFACE_NOT_FOUND";

			equal 5048 : return "ERROR_CLUSTER_INVALID_REQUEST";

			equal 5049 : return "ERROR_CLUSTER_INVALID_NETWORK_PROVIDER";

			equal 5050 : return "ERROR_CLUSTER_NODE_DOWN";

			equal 5051 : return "ERROR_CLUSTER_NODE_UNREACHABLE";

			equal 5052 : return "ERROR_CLUSTER_NODE_NOT_MEMBER";

			equal 5053 : return "ERROR_CLUSTER_JOIN_NOT_IN_PROGRESS";

			equal 5054 : return "ERROR_CLUSTER_INVALID_NETWORK";

			equal 5056 : return "ERROR_CLUSTER_NODE_UP";

			equal 5057 : return "ERROR_CLUSTER_IPADDR_IN_USE";

			equal 5058 : return "ERROR_CLUSTER_NODE_NOT_PAUSED";

			equal 5059 : return "ERROR_CLUSTER_NO_SECURITY_CONTEXT";

			equal 5060 : return "ERROR_CLUSTER_NETWORK_NOT_INTERNAL";

			equal 5061 : return "ERROR_CLUSTER_NODE_ALREADY_UP";

			equal 5062 : return "ERROR_CLUSTER_NODE_ALREADY_DOWN";

			equal 5063 : return "ERROR_CLUSTER_NETWORK_ALREADY_ONLINE";

			equal 5064 : return "ERROR_CLUSTER_NETWORK_ALREADY_OFFLINE";

			equal 5065 : return "ERROR_CLUSTER_NODE_ALREADY_MEMBER";

			equal 5066 : return "ERROR_CLUSTER_LAST_INTERNAL_NETWORK";

			equal 5067 : return "ERROR_CLUSTER_NETWORK_HAS_DEPENDENTS";

			equal 5068 : return "ERROR_INVALID_OPERATION_ON_QUORUM";

			equal 5069 : return "ERROR_DEPENDENCY_NOT_ALLOWED";

			equal 5070 : return "ERROR_CLUSTER_NODE_PAUSED";

			equal 5071 : return "ERROR_NODE_CANT_HOST_RESOURCE";

			equal 5072 : return "ERROR_CLUSTER_NODE_NOT_READY";

			equal 5073 : return "ERROR_CLUSTER_NODE_SHUTTING_DOWN";

			equal 5074 : return "ERROR_CLUSTER_JOIN_ABORTED";

			equal 5075 : return "ERROR_CLUSTER_INCOMPATIBLE_VERSIONS";

			equal 5076 : return "ERROR_CLUSTER_MAXNUM_OF_RESOURCES_EXCEEDED";

			equal 5077 : return "ERROR_CLUSTER_SYSTEM_CONFIG_CHANGED";

			equal 5078 : return "ERROR_CLUSTER_RESOURCE_TYPE_NOT_FOUND";

			equal 5079 : return "ERROR_CLUSTER_RESTYPE_NOT_SUPPORTED";

			equal 5080 : return "ERROR_CLUSTER_RESNAME_NOT_FOUND";

			equal 5081 : return "ERROR_CLUSTER_NO_RPC_PACKAGES_REGISTERED";

			equal 5082 : return "ERROR_CLUSTER_OWNER_NOT_IN_PREFLIST";

			equal 5083 : return "ERROR_CLUSTER_DATABASE_SEQMISMATCH";

			equal 5084 : return "ERROR_RESMON_INVALID_STATE";

			equal 5085 : return "ERROR_CLUSTER_GUM_NOT_LOCKER";

			equal 5086 : return "ERROR_QUORUM_DISK_NOT_FOUND";

			equal 5087 : return "ERROR_DATABASE_BACKUP_CORRUPT";

			equal 5088 : return "ERROR_CLUSTER_NODE_ALREADY_HAS_DFS_ROOT";

			equal 5089 : return "ERROR_RESOURCE_PROPERTY_UNCHANGEABLE";

			equal 5890 : return "ERROR_CLUSTER_MEMBERSHIP_INVALID_STATE";

			equal 5891 : return "ERROR_CLUSTER_QUORUMLOG_NOT_FOUND";

			equal 5892 : return "ERROR_CLUSTER_MEMBERSHIP_HALT";

			equal 5893 : return "ERROR_CLUSTER_INSTANCE_ID_MISMATCH";

			equal 5894 : return "ERROR_CLUSTER_NETWORK_NOT_FOUND_FOR_IP";

			equal 5895 : return "ERROR_CLUSTER_PROPERTY_DATA_TYPE_MISMATCH";

			equal 5896 : return "ERROR_CLUSTER_EVICT_WITHOUT_CLEANUP";

			equal 5897 : return "ERROR_CLUSTER_PARAMETER_MISMATCH";

			equal 5898 : return "ERROR_NODE_CANNOT_BE_CLUSTERED";

			equal 5899 : return "ERROR_CLUSTER_WRONG_OS_VERSION";

			equal 5900 : return "ERROR_CLUSTER_CANT_CREATE_DUP_CLUSTER_NAME";

			equal 5901 : return "ERROR_CLUSCFG_ALREADY_COMMITTED";

			equal 5902 : return "ERROR_CLUSCFG_ROLLBACK_FAILED";

			equal 5903 : return "ERROR_CLUSCFG_SYSTEM_DISK_DRIVE_LETTER_CONFLICT";

			equal 5904 : return "ERROR_CLUSTER_OLD_VERSION";

			equal 5905 : return "ERROR_CLUSTER_MISMATCHED_COMPUTER_ACCT_NAME";

			equal 5906 : return "ERROR_CLUSTER_NO_NET_ADAPTERS";

			equal 5907 : return "ERROR_CLUSTER_POISONED";

			equal 5908 : return "ERROR_CLUSTER_GROUP_MOVING";

			equal 5909 : return "ERROR_CLUSTER_RESOURCE_TYPE_BUSY";

			equal 5910 : return "ERROR_RESOURCE_CALL_TIMED_OUT";

			equal 5911 : return "ERROR_INVALID_CLUSTER_IPV6_ADDRESS";

			equal 5912 : return "ERROR_CLUSTER_INTERNAL_INVALID_FUNCTION";

			equal 5913 : return "ERROR_CLUSTER_PARAMETER_OUT_OF_BOUNDS";

			equal 5914 : return "ERROR_CLUSTER_PARTIAL_SEND";

			equal 5915 : return "ERROR_CLUSTER_REGISTRY_INVALID_FUNCTION";

			equal 5916 : return "ERROR_CLUSTER_INVALID_STRING_TERMINATION";

			equal 5917 : return "ERROR_CLUSTER_INVALID_STRING_FORMAT";

			equal 5918 : return "ERROR_CLUSTER_DATABASE_TRANSACTION_IN_PROGRESS";

			equal 5919 : return "ERROR_CLUSTER_DATABASE_TRANSACTION_NOT_IN_PROGRESS";

			equal 5920 : return "ERROR_CLUSTER_NULL_DATA";

			equal 5921 : return "ERROR_CLUSTER_PARTIAL_READ";

			equal 5922 : return "ERROR_CLUSTER_PARTIAL_WRITE";

			equal 5923 : return "ERROR_CLUSTER_CANT_DESERIALIZE_DATA";

			equal 5924 : return "ERROR_DEPENDENT_RESOURCE_PROPERTY_CONFLICT";

			equal 5925 : return "ERROR_CLUSTER_NO_QUORUM";

			equal 5926 : return "ERROR_CLUSTER_INVALID_IPV6_NETWORK";

			equal 5927 : return "ERROR_CLUSTER_INVALID_IPV6_TUNNEL_NETWORK";

			equal 5928 : return "ERROR_QUORUM_NOT_ALLOWED_IN_THIS_GROUP";

			equal 5929 : return "ERROR_DEPENDENCY_TREE_TOO_COMPLEX";

			equal 5930 : return "ERROR_EXCEPTION_IN_RESOURCE_CALL";

			equal 5931 : return "ERROR_CLUSTER_RHS_FAILED_INITIALIZATION";

			equal 5932 : return "ERROR_CLUSTER_NOT_INSTALLED";

			equal 5933 : return "ERROR_CLUSTER_RESOURCES_MUST_BE_ONLINE_ON_THE_SAME_NODE";

			equal 5934 : return "ERROR_CLUSTER_MAX_NODES_IN_CLUSTER";

			equal 5935 : return "ERROR_CLUSTER_TOO_MANY_NODES";

			equal 5936 : return "ERROR_CLUSTER_OBJECT_ALREADY_USED";

			equal 5937 : return "ERROR_NONCORE_GROUPS_FOUND";

			equal 5938 : return "ERROR_FILE_SHARE_RESOURCE_CONFLICT";

			equal 5939 : return "ERROR_CLUSTER_EVICT_INVALID_REQUEST";

			equal 5940 : return "ERROR_CLUSTER_SINGLETON_RESOURCE";

			equal 5941 : return "ERROR_CLUSTER_GROUP_SINGLETON_RESOURCE";

			equal 5942 : return "ERROR_CLUSTER_RESOURCE_PROVIDER_FAILED";

			equal 5943 : return "ERROR_CLUSTER_RESOURCE_CONFIGURATION_ERROR";

			equal 5944 : return "ERROR_CLUSTER_GROUP_BUSY";

			equal 5945 : return "ERROR_CLUSTER_NOT_SHARED_VOLUME";

			equal 5946 : return "ERROR_CLUSTER_INVALID_SECURITY_DESCRIPTOR";

			equal 5947 : return "ERROR_CLUSTER_SHARED_VOLUMES_IN_USE";

			equal 5948 : return "ERROR_CLUSTER_USE_SHARED_VOLUMES_API";

			equal 5949 : return "ERROR_CLUSTER_BACKUP_IN_PROGRESS";

			equal 5950 : return "ERROR_NON_CSV_PATH";

			equal 5951 : return "ERROR_CSV_VOLUME_NOT_LOCAL";

			equal 5952 : return "ERROR_CLUSTER_WATCHDOG_TERMINATING";

			equal 5953 : return "ERROR_CLUSTER_RESOURCE_VETOED_MOVE_INCOMPATIBLE_NODES";

			equal 5954 : return "ERROR_CLUSTER_INVALID_NODE_WEIGHT";

			equal 5955 : return "ERROR_CLUSTER_RESOURCE_VETOED_CALL";

			equal 5956 : return "ERROR_RESMON_SYSTEM_RESOURCES_LACKING";

			equal 5957 : return "ERROR_CLUSTER_RESOURCE_VETOED_MOVE_NOT_ENOUGH_RESOURCES_ON_DESTINATION";

			equal 5958 : return "ERROR_CLUSTER_RESOURCE_VETOED_MOVE_NOT_ENOUGH_RESOURCES_ON_SOURCE";

			equal 5959 : return "ERROR_CLUSTER_GROUP_QUEUED";

			equal 5960 : return "ERROR_CLUSTER_RESOURCE_LOCKED_STATUS";

			equal 5961 : return "ERROR_CLUSTER_SHARED_VOLUME_FAILOVER_NOT_ALLOWED";

			equal 5962 : return "ERROR_CLUSTER_NODE_DRAIN_IN_PROGRESS";

			equal 5963 : return "ERROR_CLUSTER_DISK_NOT_CONNECTED";

			equal 5964 : return "ERROR_DISK_NOT_CSV_CAPABLE";

			equal 5965 : return "ERROR_RESOURCE_NOT_IN_AVAILABLE_STORAGE";

			equal 5966 : return "ERROR_CLUSTER_SHARED_VOLUME_REDIRECTED";

			equal 5967 : return "ERROR_CLUSTER_SHARED_VOLUME_NOT_REDIRECTED";

			equal 5968 : return "ERROR_CLUSTER_CANNOT_RETURN_PROPERTIES";

			equal 5969 : return "ERROR_CLUSTER_RESOURCE_CONTAINS_UNSUPPORTED_DIFF_AREA_FOR_SHARED_VOLUMES";

			equal 5970 : return "ERROR_CLUSTER_RESOURCE_IS_IN_MAINTENANCE_MODE";

			equal 5971 : return "ERROR_CLUSTER_AFFINITY_CONFLICT";

			equal 5972 : return "ERROR_CLUSTER_RESOURCE_IS_REPLICA_VIRTUAL_MACHINE";

			//------------------------------------------------------------------------

			equal 6000 : return "ERROR_ENCRYPTION_FAILED";

			equal 6001 : return "ERROR_DECRYPTION_FAILED";

			equal 6002 : return "ERROR_FILE_ENCRYPTED";

			equal 6003 : return "ERROR_NO_RECOVERY_POLICY";

			equal 6004 : return "ERROR_NO_EFS";

			equal 6005 : return "ERROR_WRONG_EFS";

			equal 6006 : return "ERROR_NO_USER_KEYS";

			equal 6007 : return "ERROR_FILE_NOT_ENCRYPTED";

			equal 6008 : return "ERROR_NOT_EXPORT_FORMAT";

			equal 6009 : return "ERROR_FILE_READ_ONLY";

			equal 6010 : return "ERROR_DIR_EFS_DISALLOWED";

			equal 6011 : return "ERROR_EFS_SERVER_NOT_TRUSTED";

			equal 6012 : return "ERROR_BAD_RECOVERY_POLICY";

			equal 6013 : return "ERROR_EFS_ALG_BLOB_TOO_BIG";

			equal 6014 : return "ERROR_VOLUME_NOT_SUPPORT_EFS";

			equal 6015 : return "ERROR_EFS_DISABLED";

			equal 6016 : return "ERROR_EFS_VERSION_NOT_SUPPORT";

			equal 6017 : return "ERROR_CS_ENCRYPTION_INVALID_SERVER_RESPONSE";

			equal 6018 : return "ERROR_CS_ENCRYPTION_UNSUPPORTED_SERVER";

			equal 6019 : return "ERROR_CS_ENCRYPTION_EXISTING_ENCRYPTED_FILE";

			equal 6020 : return "ERROR_CS_ENCRYPTION_NEW_ENCRYPTED_FILE";

			equal 6021 : return "ERROR_CS_ENCRYPTION_FILE_NOT_CSE";

			equal 6022 : return "ERROR_ENCRYPTION_POLICY_DENIES_OPERATION";

			equal 6118 : return "ERROR_NO_BROWSER_SERVERS_FOUND";

			equal 6200 : return "SCHED_E_SERVICE_NOT_LOCALSYSTEM";

			equal 6600 : return "ERROR_LOG_SECTOR_INVALID";

			equal 6601 : return "ERROR_LOG_SECTOR_PARITY_INVALID";

			equal 6602 : return "ERROR_LOG_SECTOR_REMAPPED";

			equal 6603 : return "ERROR_LOG_BLOCK_INCOMPLETE";

			equal 6604 : return "ERROR_LOG_INVALID_RANGE";

			equal 6605 : return "ERROR_LOG_BLOCKS_EXHAUSTED";

			equal 6606 : return "ERROR_LOG_READ_CONTEXT_INVALID";

			equal 6607 : return "ERROR_LOG_RESTART_INVALID";

			equal 6608 : return "ERROR_LOG_BLOCK_VERSION";

			equal 6609 : return "ERROR_LOG_BLOCK_INVALID";

			equal 6610 : return "ERROR_LOG_READ_MODE_INVALID";

			equal 6611 : return "ERROR_LOG_NO_RESTART";

			equal 6612 : return "ERROR_LOG_METADATA_CORRUPT";

			equal 6613 : return "ERROR_LOG_METADATA_INVALID";

			equal 6614 : return "ERROR_LOG_METADATA_INCONSISTENT";

			equal 6615 : return "ERROR_LOG_RESERVATION_INVALID";

			equal 6616 : return "ERROR_LOG_CANT_DELETE";

			equal 6617 : return "ERROR_LOG_CONTAINER_LIMIT_EXCEEDED";

			equal 6618 : return "ERROR_LOG_START_OF_LOG";

			equal 6619 : return "ERROR_LOG_POLICY_ALREADY_INSTALLED";

			equal 6620 : return "ERROR_LOG_POLICY_NOT_INSTALLED";

			equal 6621 : return "ERROR_LOG_POLICY_INVALID";

			equal 6622 : return "ERROR_LOG_POLICY_CONFLICT";

			equal 6623 : return "ERROR_LOG_PINNED_ARCHIVE_TAIL";

			equal 6624 : return "ERROR_LOG_RECORD_NONEXISTENT";

			equal 6625 : return "ERROR_LOG_RECORDS_RESERVED_INVALID";

			equal 6626 : return "ERROR_LOG_SPACE_RESERVED_INVALID";

			equal 6627 : return "ERROR_LOG_TAIL_INVALID";

			equal 6628 : return "ERROR_LOG_FULL";

			equal 6629 : return "ERROR_COULD_NOT_RESIZE_LOG";

			equal 6630 : return "ERROR_LOG_MULTIPLEXED";

			equal 6631 : return "ERROR_LOG_DEDICATED";

			equal 6632 : return "ERROR_LOG_ARCHIVE_NOT_IN_PROGRESS";

			equal 6633 : return "ERROR_LOG_ARCHIVE_IN_PROGRESS";

			equal 6634 : return "ERROR_LOG_EPHEMERAL";

			equal 6635 : return "ERROR_LOG_NOT_ENOUGH_CONTAINERS";

			equal 6636 : return "ERROR_LOG_CLIENT_ALREADY_REGISTERED";

			equal 6637 : return "ERROR_LOG_CLIENT_NOT_REGISTERED";

			equal 6638 : return "ERROR_LOG_FULL_HANDLER_IN_PROGRESS";

			equal 6639 : return "ERROR_LOG_CONTAINER_READ_FAILED";

			equal 6640 : return "ERROR_LOG_CONTAINER_WRITE_FAILED";

			equal 6641 : return "ERROR_LOG_CONTAINER_OPEN_FAILED";

			equal 6642 : return "ERROR_LOG_CONTAINER_STATE_INVALID";

			equal 6643 : return "ERROR_LOG_STATE_INVALID";

			equal 6644 : return "ERROR_LOG_PINNED";

			equal 6645 : return "ERROR_LOG_METADATA_FLUSH_FAILED";

			equal 6646 : return "ERROR_LOG_INCONSISTENT_SECURITY";

			equal 6647 : return "ERROR_LOG_APPENDED_FLUSH_FAILED";

			equal 6648 : return "ERROR_LOG_PINNED_RESERVATION";

			equal 6700 : return "ERROR_INVALID_TRANSACTION";

			equal 6701 : return "ERROR_TRANSACTION_NOT_ACTIVE";

			equal 6702 : return "ERROR_TRANSACTION_REQUEST_NOT_VALID";

			equal 6703 : return "ERROR_TRANSACTION_NOT_REQUESTED";

			equal 6704 : return "ERROR_TRANSACTION_ALREADY_ABORTED";

			equal 6705 : return "ERROR_TRANSACTION_ALREADY_COMMITTED";

			equal 6706 : return "ERROR_TM_INITIALIZATION_FAILED";

			equal 6707 : return "ERROR_RESOURCEMANAGER_READ_ONLY";

			equal 6708 : return "ERROR_TRANSACTION_NOT_JOINED";

			equal 6709 : return "ERROR_TRANSACTION_SUPERIOR_EXISTS";

			equal 6710 : return "ERROR_CRM_PROTOCOL_ALREADY_EXISTS";

			equal 6711 : return "ERROR_TRANSACTION_PROPAGATION_FAILED";

			equal 6712 : return "ERROR_CRM_PROTOCOL_NOT_FOUND";

			equal 6713 : return "ERROR_TRANSACTION_INVALID_MARSHALL_BUFFER";

			equal 6714 : return "ERROR_CURRENT_TRANSACTION_NOT_VALID";

			equal 6715 : return "ERROR_TRANSACTION_NOT_FOUND";

			equal 6716 : return "ERROR_RESOURCEMANAGER_NOT_FOUND";

			equal 6717 : return "ERROR_ENLISTMENT_NOT_FOUND";

			equal 6718 : return "ERROR_TRANSACTIONMANAGER_NOT_FOUND";

			equal 6719 : return "ERROR_TRANSACTIONMANAGER_NOT_ONLINE";

			equal 6720 : return "ERROR_TRANSACTIONMANAGER_RECOVERY_NAME_COLLISION";

			equal 6721 : return "ERROR_TRANSACTION_NOT_ROOT";

			equal 6722 : return "ERROR_TRANSACTION_OBJECT_EXPIRED";

			equal 6723 : return "ERROR_TRANSACTION_RESPONSE_NOT_ENLISTED";

			equal 6724 : return "ERROR_TRANSACTION_RECORD_TOO_LONG";

			equal 6725 : return "ERROR_IMPLICIT_TRANSACTION_NOT_SUPPORTED";

			equal 6726 : return "ERROR_TRANSACTION_INTEGRITY_VIOLATED";

			equal 6727 : return "ERROR_TRANSACTIONMANAGER_IDENTITY_MISMATCH";

			equal 6728 : return "ERROR_RM_CANNOT_BE_FROZEN_FOR_SNAPSHOT";

			equal 6729 : return "ERROR_TRANSACTION_MUST_WRITETHROUGH";

			equal 6730 : return "ERROR_TRANSACTION_NO_SUPERIOR";

			equal 6731 : return "ERROR_HEURISTIC_DAMAGE_POSSIBLE";

			equal 6800 : return "ERROR_TRANSACTIONAL_CONFLICT";

			equal 6801 : return "ERROR_RM_NOT_ACTIVE";

			equal 6802 : return "ERROR_RM_METADATA_CORRUPT";

			equal 6803 : return "ERROR_DIRECTORY_NOT_RM";

			equal 6805 : return "ERROR_TRANSACTIONS_UNSUPPORTED_REMOTE";

			equal 6806 : return "ERROR_LOG_RESIZE_INVALID_SIZE";

			equal 6807 : return "ERROR_OBJECT_NO_LONGER_EXISTS";

			equal 6808 : return "ERROR_STREAM_MINIVERSION_NOT_FOUND";

			equal 6809 : return "ERROR_STREAM_MINIVERSION_NOT_VALID";

			equal 6810 : return "ERROR_MINIVERSION_INACCESSIBLE_FROM_SPECIFIED_TRANSACTION";

			equal 6811 : return "ERROR_CANT_OPEN_MINIVERSION_WITH_MODIFY_INTENT";

			equal 6812 : return "ERROR_CANT_CREATE_MORE_STREAM_MINIVERSIONS";

			equal 6814 : return "ERROR_REMOTE_FILE_VERSION_MISMATCH";

			equal 6815 : return "ERROR_HANDLE_NO_LONGER_VALID";

			equal 6816 : return "ERROR_NO_TXF_METADATA";

			equal 6817 : return "ERROR_LOG_CORRUPTION_DETECTED";

			equal 6818 : return "ERROR_CANT_RECOVER_WITH_HANDLE_OPEN";

			equal 6819 : return "ERROR_RM_DISCONNECTED";

			equal 6820 : return "ERROR_ENLISTMENT_NOT_SUPERIOR";

			equal 6821 : return "ERROR_RECOVERY_NOT_NEEDED";

			equal 6822 : return "ERROR_RM_ALREADY_STARTED";

			equal 6823 : return "ERROR_FILE_IDENTITY_NOT_PERSISTENT";

			equal 6824 : return "ERROR_CANT_BREAK_TRANSACTIONAL_DEPENDENCY";

			equal 6825 : return "ERROR_CANT_CROSS_RM_BOUNDARY";

			equal 6826 : return "ERROR_TXF_DIR_NOT_EMPTY";

			equal 6827 : return "ERROR_INDOUBT_TRANSACTIONS_EXIST";

			equal 6828 : return "ERROR_TM_VOLATILE";

			equal 6829 : return "ERROR_ROLLBACK_TIMER_EXPIRED";

			equal 6830 : return "ERROR_TXF_ATTRIBUTE_CORRUPT";

			equal 6831 : return "ERROR_EFS_NOT_ALLOWED_IN_TRANSACTION";

			equal 6832 : return "ERROR_TRANSACTIONAL_OPEN_NOT_ALLOWED";

			equal 6833 : return "ERROR_LOG_GROWTH_FAILED";

			equal 6834 : return "ERROR_TRANSACTED_MAPPING_UNSUPPORTED_REMOTE";

			equal 6835 : return "ERROR_TXF_METADATA_ALREADY_PRESENT";

			equal 6836 : return "ERROR_TRANSACTION_SCOPE_CALLBACKS_NOT_SET";

			equal 6837 : return "ERROR_TRANSACTION_REQUIRED_PROMOTION";

			equal 6838 : return "ERROR_CANNOT_EXECUTE_FILE_IN_TRANSACTION";

			equal 6839 : return "ERROR_TRANSACTIONS_NOT_FROZEN";

			equal 6840 : return "ERROR_TRANSACTION_FREEZE_IN_PROGRESS";

			equal 6841 : return "ERROR_NOT_SNAPSHOT_VOLUME";

			equal 6842 : return "ERROR_NO_SAVEPOINT_WITH_OPEN_FILES";

			equal 6843 : return "ERROR_DATA_LOST_REPAIR";

			equal 6844 : return "ERROR_SPARSE_NOT_ALLOWED_IN_TRANSACTION";

			equal 6845 : return "ERROR_TM_IDENTITY_MISMATCH";

			equal 6846 : return "ERROR_FLOATED_SECTION";

			equal 6847 : return "ERROR_CANNOT_ACCEPT_TRANSACTED_WORK";

			equal 6848 : return "ERROR_CANNOT_ABORT_TRANSACTIONS";

			equal 6849 : return "ERROR_BAD_CLUSTERS";

			equal 6850 : return "ERROR_COMPRESSION_NOT_ALLOWED_IN_TRANSACTION";

			equal 6851 : return "ERROR_VOLUME_DIRTY";

			equal 6852 : return "ERROR_NO_LINK_TRACKING_IN_TRANSACTION";

			equal 6853 : return "ERROR_OPERATION_NOT_SUPPORTED_IN_TRANSACTION";

			equal 6854 : return "ERROR_EXPIRED_HANDLE";

			equal 6855 : return "ERROR_TRANSACTION_NOT_ENLISTED";

			equal 7001 : return "ERROR_CTX_WINSTATION_NAME_INVALID";

			equal 7002 : return "ERROR_CTX_INVALID_PD";

			equal 7003 : return "ERROR_CTX_PD_NOT_FOUND";

			equal 7004 : return "ERROR_CTX_WD_NOT_FOUND";

			equal 7005 : return "ERROR_CTX_CANNOT_MAKE_EVENTLOG_ENTRY";

			equal 7006 : return "ERROR_CTX_SERVICE_NAME_COLLISION";

			equal 7007 : return "ERROR_CTX_CLOSE_PENDING";

			equal 7008 : return "ERROR_CTX_NO_OUTBUF";

			equal 7009 : return "ERROR_CTX_MODEM_INF_NOT_FOUND";

			equal 7010 : return "ERROR_CTX_INVALID_MODEMNAME";

			equal 7011 : return "ERROR_CTX_MODEM_RESPONSE_ERROR";

			equal 7012 : return "ERROR_CTX_MODEM_RESPONSE_TIMEOUT";

			equal 7013 : return "ERROR_CTX_MODEM_RESPONSE_NO_CARRIER";

			equal 7014 : return "ERROR_CTX_MODEM_RESPONSE_NO_DIALTONE";

			equal 7015 : return "ERROR_CTX_MODEM_RESPONSE_BUSY";

			equal 7016 : return "ERROR_CTX_MODEM_RESPONSE_VOICE";

			equal 7017 : return "ERROR_CTX_TD_ERROR";

			equal 7022 : return "ERROR_CTX_WINSTATION_NOT_FOUND";

			equal 7023 : return "ERROR_CTX_WINSTATION_ALREADY_EXISTS";

			equal 7024 : return "ERROR_CTX_WINSTATION_BUSY";

			equal 7025 : return "ERROR_CTX_BAD_VIDEO_MODE";

			equal 7035 : return "ERROR_CTX_GRAPHICS_INVALID";

			equal 7037 : return "ERROR_CTX_LOGON_DISABLED";

			equal 7038 : return "ERROR_CTX_NOT_CONSOLE";

			equal 7040 : return "ERROR_CTX_CLIENT_QUERY_TIMEOUT";

			equal 7041 : return "ERROR_CTX_CONSOLE_DISCONNECT";

			equal 7042 : return "ERROR_CTX_CONSOLE_CONNECT";

			equal 7044 : return "ERROR_CTX_SHADOW_DENIED";

			equal 7045 : return "ERROR_CTX_WINSTATION_ACCESS_DENIED";

			equal 7049 : return "ERROR_CTX_INVALID_WD";

			equal 7050 : return "ERROR_CTX_SHADOW_INVALID";

			equal 7051 : return "ERROR_CTX_SHADOW_DISABLED";

			equal 7052 : return "ERROR_CTX_CLIENT_LICENSE_IN_USE";

			equal 7053 : return "ERROR_CTX_CLIENT_LICENSE_NOT_SET";

			equal 7054 : return "ERROR_CTX_LICENSE_NOT_AVAILABLE";

			equal 7055 : return "ERROR_CTX_LICENSE_CLIENT_INVALID";

			equal 7056 : return "ERROR_CTX_LICENSE_EXPIRED";

			equal 7057 : return "ERROR_CTX_SHADOW_NOT_RUNNING";

			equal 7058 : return "ERROR_CTX_SHADOW_ENDED_BY_MODE_CHANGE";

			equal 7059 : return "ERROR_ACTIVATION_COUNT_EXCEEDED";

			equal 7060 : return "ERROR_CTX_WINSTATIONS_DISABLED";

			equal 7061 : return "ERROR_CTX_ENCRYPTION_LEVEL_REQUIRED";

			equal 7062 : return "ERROR_CTX_SESSION_IN_USE";

			equal 7063 : return "ERROR_CTX_NO_FORCE_LOGOFF";

			equal 7064 : return "ERROR_CTX_ACCOUNT_RESTRICTION";

			equal 7065 : return "ERROR_RDP_PROTOCOL_ERROR";

			equal 7066 : return "ERROR_CTX_CDM_CONNECT";

			equal 7067 : return "ERROR_CTX_CDM_DISCONNECT";

			equal 7068 : return "ERROR_CTX_SECURITY_LAYER_ERROR";

			equal 7069 : return "ERROR_TS_INCOMPATIBLE_SESSIONS";

			equal 7070 : return "ERROR_TS_VIDEO_SUBSYSTEM_ERROR";

			equal 8001 : return "FRS_ERR_INVALID_API_SEQUENCE";

			equal 8002 : return "FRS_ERR_STARTING_SERVICE";

			equal 8003 : return "FRS_ERR_STOPPING_SERVICE";

			equal 8004 : return "FRS_ERR_INTERNAL_API";

			equal 8005 : return "FRS_ERR_INTERNAL";

			equal 8006 : return "FRS_ERR_SERVICE_COMM";

			equal 8007 : return "FRS_ERR_INSUFFICIENT_PRIV";

			equal 8008 : return "FRS_ERR_AUTHENTICATION";

			equal 8009 : return "FRS_ERR_PARENT_INSUFFICIENT_PRIV";

			equal 8010 : return "FRS_ERR_PARENT_AUTHENTICATION";

			equal 8011 : return "FRS_ERR_CHILD_TO_PARENT_COMM";

			equal 8012 : return "FRS_ERR_PARENT_TO_CHILD_COMM";

			equal 8013 : return "FRS_ERR_SYSVOL_POPULATE";

			equal 8014 : return "FRS_ERR_SYSVOL_POPULATE_TIMEOUT";

			equal 8015 : return "FRS_ERR_SYSVOL_IS_BUSY";

			equal 8016 : return "FRS_ERR_SYSVOL_DEMOTE";

			equal 8017 : return "FRS_ERR_INVALID_SERVICE_PARAMETER";

			//------------------------------------------------------------------------

			equal 8200 : return "ERROR_DS_NOT_INSTALLED";

			equal 8201 : return "ERROR_DS_MEMBERSHIP_EVALUATED_LOCALLY";

			equal 8202 : return "ERROR_DS_NO_ATTRIBUTE_OR_VALUE";

			equal 8203 : return "ERROR_DS_INVALID_ATTRIBUTE_SYNTAX";

			equal 8204 : return "ERROR_DS_ATTRIBUTE_TYPE_UNDEFINED";

			equal 8205 : return "ERROR_DS_ATTRIBUTE_OR_VALUE_EXISTS";

			equal 8206 : return "ERROR_DS_BUSY";

			equal 8207 : return "ERROR_DS_UNAVAILABLE";

			equal 8208 : return "ERROR_DS_NO_RIDS_ALLOCATED";

			equal 8209 : return "ERROR_DS_NO_MORE_RIDS";

			equal 8210 : return "ERROR_DS_INCORRECT_ROLE_OWNER";

			equal 8211 : return "ERROR_DS_RIDMGR_INIT_ERROR";

			equal 8212 : return "ERROR_DS_OBJ_CLASS_VIOLATION";

			equal 8213 : return "ERROR_DS_CANT_ON_NON_LEAF";

			equal 8214 : return "ERROR_DS_CANT_ON_RDN";

			equal 8215 : return "ERROR_DS_CANT_MOD_OBJ_CLASS";

			equal 8216 : return "ERROR_DS_CROSS_DOM_MOVE_ERROR";

			equal 8217 : return "ERROR_DS_GC_NOT_AVAILABLE";

			equal 8218 : return "ERROR_SHARED_POLICY";

			equal 8219 : return "ERROR_POLICY_OBJECT_NOT_FOUND";

			equal 8220 : return "ERROR_POLICY_ONLY_IN_DS";

			equal 8221 : return "ERROR_PROMOTION_ACTIVE";

			equal 8222 : return "ERROR_NO_PROMOTION_ACTIVE";

			equal 8224 : return "ERROR_DS_OPERATIONS_ERROR";

			equal 8225 : return "ERROR_DS_PROTOCOL_ERROR";

			equal 8226 : return "ERROR_DS_TIMELIMIT_EXCEEDED";

			equal 8227 : return "ERROR_DS_SIZELIMIT_EXCEEDED";

			equal 8228 : return "ERROR_DS_ADMIN_LIMIT_EXCEEDED";

			equal 8229 : return "ERROR_DS_COMPARE_FALSE";

			equal 8230 : return "ERROR_DS_COMPARE_TRUE";

			equal 8231 : return "ERROR_DS_AUTH_METHOD_NOT_SUPPORTED";

			equal 8232 : return "ERROR_DS_STRONG_AUTH_REQUIRED";

			equal 8233 : return "ERROR_DS_INAPPROPRIATE_AUTH";

			equal 8234 : return "ERROR_DS_AUTH_UNKNOWN";

			equal 8235 : return "ERROR_DS_REFERRAL";

			equal 8236 : return "ERROR_DS_UNAVAILABLE_CRIT_EXTENSION";

			equal 8237 : return "ERROR_DS_CONFIDENTIALITY_REQUIRED";

			equal 8238 : return "ERROR_DS_INAPPROPRIATE_MATCHING";

			equal 8239 : return "ERROR_DS_CONSTRAINT_VIOLATION";

			equal 8240 : return "ERROR_DS_NO_SUCH_OBJECT";

			equal 8241 : return "ERROR_DS_ALIAS_PROBLEM";

			equal 8242 : return "ERROR_DS_INVALID_DN_SYNTAX";

			equal 8243 : return "ERROR_DS_IS_LEAF";

			equal 8244 : return "ERROR_DS_ALIAS_DEREF_PROBLEM";

			equal 8245 : return "ERROR_DS_UNWILLING_TO_PERFORM";

			equal 8246 : return "ERROR_DS_LOOP_DETECT";

			equal 8247 : return "ERROR_DS_NAMING_VIOLATION";

			equal 8248 : return "ERROR_DS_OBJECT_RESULTS_TOO_LARGE";

			equal 8249 : return "ERROR_DS_AFFECTS_MULTIPLE_DSAS";

			equal 8250 : return "ERROR_DS_SERVER_DOWN";

			equal 8251 : return "ERROR_DS_LOCAL_ERROR";

			equal 8252 : return "ERROR_DS_ENCODING_ERROR";

			equal 8253 : return "ERROR_DS_DECODING_ERROR";

			equal 8254 : return "ERROR_DS_FILTER_UNKNOWN";

			equal 8255 : return "ERROR_DS_PARAM_ERROR";

			equal 8256 : return "ERROR_DS_NOT_SUPPORTED";

			equal 8257 : return "ERROR_DS_NO_RESULTS_RETURNED";

			equal 8258 : return "ERROR_DS_CONTROL_NOT_FOUND";

			equal 8259 : return "ERROR_DS_CLIENT_LOOP";

			equal 8260 : return "ERROR_DS_REFERRAL_LIMIT_EXCEEDED";

			equal 8261 : return "ERROR_DS_SORT_CONTROL_MISSING";

			equal 8262 : return "ERROR_DS_OFFSET_RANGE_ERROR";

			equal 8263 : return "ERROR_DS_RIDMGR_DISABLED";

			equal 8301 : return "ERROR_DS_ROOT_MUST_BE_NC";

			equal 8302 : return "ERROR_DS_ADD_REPLICA_INHIBITED";

			equal 8303 : return "ERROR_DS_ATT_NOT_DEF_IN_SCHEMA";

			equal 8304 : return "ERROR_DS_MAX_OBJ_SIZE_EXCEEDED";

			equal 8305 : return "ERROR_DS_OBJ_STRING_NAME_EXISTS";

			equal 8306 : return "ERROR_DS_NO_RDN_DEFINED_IN_SCHEMA";

			equal 8307 : return "ERROR_DS_RDN_DOESNT_MATCH_SCHEMA";

			equal 8308 : return "ERROR_DS_NO_REQUESTED_ATTS_FOUND";

			equal 8309 : return "ERROR_DS_USER_BUFFER_TO_SMALL";

			equal 8310 : return "ERROR_DS_ATT_IS_NOT_ON_OBJ";

			equal 8311 : return "ERROR_DS_ILLEGAL_MOD_OPERATION";

			equal 8312 : return "ERROR_DS_OBJ_TOO_LARGE";

			equal 8313 : return "ERROR_DS_BAD_INSTANCE_TYPE";

			equal 8314 : return "ERROR_DS_MASTERDSA_REQUIRED";

			equal 8315 : return "ERROR_DS_OBJECT_CLASS_REQUIRED";

			equal 8316 : return "ERROR_DS_MISSING_REQUIRED_ATT";

			equal 8317 : return "ERROR_DS_ATT_NOT_DEF_FOR_CLASS";

			equal 8318 : return "ERROR_DS_ATT_ALREADY_EXISTS";

			equal 8320 : return "ERROR_DS_CANT_ADD_ATT_VALUES";

			equal 8321 : return "ERROR_DS_SINGLE_VALUE_CONSTRAINT";

			equal 8322 : return "ERROR_DS_RANGE_CONSTRAINT";

			equal 8323 : return "ERROR_DS_ATT_VAL_ALREADY_EXISTS";

			equal 8324 : return "ERROR_DS_CANT_REM_MISSING_ATT";

			equal 8325 : return "ERROR_DS_CANT_REM_MISSING_ATT_VAL";

			equal 8326 : return "ERROR_DS_ROOT_CANT_BE_SUBREF";

			equal 8327 : return "ERROR_DS_NO_CHAINING";

			equal 8328 : return "ERROR_DS_NO_CHAINED_EVAL";

			equal 8329 : return "ERROR_DS_NO_PARENT_OBJECT";

			equal 8330 : return "ERROR_DS_PARENT_IS_AN_ALIAS";

			equal 8331 : return "ERROR_DS_CANT_MIX_MASTER_AND_REPS";

			equal 8332 : return "ERROR_DS_CHILDREN_EXIST";

			equal 8333 : return "ERROR_DS_OBJ_NOT_FOUND";

			equal 8334 : return "ERROR_DS_ALIASED_OBJ_MISSING";

			equal 8335 : return "ERROR_DS_BAD_NAME_SYNTAX";

			equal 8336 : return "ERROR_DS_ALIAS_POINTS_TO_ALIAS";

			equal 8337 : return "ERROR_DS_CANT_DEREF_ALIAS";

			equal 8338 : return "ERROR_DS_OUT_OF_SCOPE";

			equal 8339 : return "ERROR_DS_OBJECT_BEING_REMOVED";

			equal 8340 : return "ERROR_DS_CANT_DELETE_DSA_OBJ";

			equal 8341 : return "ERROR_DS_GENERIC_ERROR";

			equal 8342 : return "ERROR_DS_DSA_MUST_BE_INT_MASTER";

			equal 8343 : return "ERROR_DS_CLASS_NOT_DSA";

			equal 8344 : return "ERROR_DS_INSUFF_ACCESS_RIGHTS";

			equal 8345 : return "ERROR_DS_ILLEGAL_SUPERIOR";

			equal 8346 : return "ERROR_DS_ATTRIBUTE_OWNED_BY_SAM";

			equal 8347 : return "ERROR_DS_NAME_TOO_MANY_PARTS";

			equal 8348 : return "ERROR_DS_NAME_TOO_LONG";

			equal 8349 : return "ERROR_DS_NAME_VALUE_TOO_LONG";

			equal 8350 : return "ERROR_DS_NAME_UNPARSEABLE";

			equal 8351 : return "ERROR_DS_NAME_TYPE_UNKNOWN";

			equal 8352 : return "ERROR_DS_NOT_AN_OBJECT";

			equal 8353 : return "ERROR_DS_SEC_DESC_TOO_SHORT";

			equal 8354 : return "ERROR_DS_SEC_DESC_INVALID";

			equal 8355 : return "ERROR_DS_NO_DELETED_NAME";

			equal 8356 : return "ERROR_DS_SUBREF_MUST_HAVE_PARENT";

			equal 8357 : return "ERROR_DS_NCNAME_MUST_BE_NC";

			equal 8358 : return "ERROR_DS_CANT_ADD_SYSTEM_ONLY";

			equal 8359 : return "ERROR_DS_CLASS_MUST_BE_CONCRETE";

			equal 8360 : return "ERROR_DS_INVALID_DMD";

			equal 8361 : return "ERROR_DS_OBJ_GUID_EXISTS";

			equal 8362 : return "ERROR_DS_NOT_ON_BACKLINK";

			equal 8363 : return "ERROR_DS_NO_CROSSREF_FOR_NC";

			equal 8364 : return "ERROR_DS_SHUTTING_DOWN";

			equal 8365 : return "ERROR_DS_UNKNOWN_OPERATION";

			equal 8366 : return "ERROR_DS_INVALID_ROLE_OWNER";

			equal 8367 : return "ERROR_DS_COULDNT_CONTACT_FSMO";

			equal 8368 : return "ERROR_DS_CROSS_NC_DN_RENAME";

			equal 8369 : return "ERROR_DS_CANT_MOD_SYSTEM_ONLY";

			equal 8370 : return "ERROR_DS_REPLICATOR_ONLY";

			equal 8371 : return "ERROR_DS_OBJ_CLASS_NOT_DEFINED";

			equal 8372 : return "ERROR_DS_OBJ_CLASS_NOT_SUBCLASS";

			equal 8373 : return "ERROR_DS_NAME_REFERENCE_INVALID";

			equal 8374 : return "ERROR_DS_CROSS_REF_EXISTS";

			equal 8375 : return "ERROR_DS_CANT_DEL_MASTER_CROSSREF";

			equal 8376 : return "ERROR_DS_SUBTREE_NOTIFY_NOT_NC_HEAD";

			equal 8377 : return "ERROR_DS_NOTIFY_FILTER_TOO_COMPLEX";

			equal 8378 : return "ERROR_DS_DUP_RDN";

			equal 8379 : return "ERROR_DS_DUP_OID";

			equal 8380 : return "ERROR_DS_DUP_MAPI_ID";

			equal 8381 : return "ERROR_DS_DUP_SCHEMA_ID_GUID";

			equal 8382 : return "ERROR_DS_DUP_LDAP_DISPLAY_NAME";

			equal 8383 : return "ERROR_DS_SEMANTIC_ATT_TEST";

			equal 8384 : return "ERROR_DS_SYNTAX_MISMATCH";

			equal 8385 : return "ERROR_DS_EXISTS_IN_MUST_HAVE";

			equal 8386 : return "ERROR_DS_EXISTS_IN_MAY_HAVE";

			equal 8387 : return "ERROR_DS_NONEXISTENT_MAY_HAVE";

			equal 8388 : return "ERROR_DS_NONEXISTENT_MUST_HAVE";

			equal 8389 : return "ERROR_DS_AUX_CLS_TEST_FAIL";

			equal 8390 : return "ERROR_DS_NONEXISTENT_POSS_SUP";

			equal 8391 : return "ERROR_DS_SUB_CLS_TEST_FAIL";

			equal 8392 : return "ERROR_DS_BAD_RDN_ATT_ID_SYNTAX";

			equal 8393 : return "ERROR_DS_EXISTS_IN_AUX_CLS";

			equal 8394 : return "ERROR_DS_EXISTS_IN_SUB_CLS";

			equal 8395 : return "ERROR_DS_EXISTS_IN_POSS_SUP";

			equal 8396 : return "ERROR_DS_RECALCSCHEMA_FAILED";

			equal 8397 : return "ERROR_DS_TREE_DELETE_NOT_FINISHED";

			equal 8398 : return "ERROR_DS_CANT_DELETE";

			equal 8399 : return "ERROR_DS_ATT_SCHEMA_REQ_ID";

			equal 8400 : return "ERROR_DS_BAD_ATT_SCHEMA_SYNTAX";

			equal 8401 : return "ERROR_DS_CANT_CACHE_ATT";

			equal 8402 : return "ERROR_DS_CANT_CACHE_CLASS";

			equal 8403 : return "ERROR_DS_CANT_REMOVE_ATT_CACHE";

			equal 8404 : return "ERROR_DS_CANT_REMOVE_CLASS_CACHE";

			equal 8405 : return "ERROR_DS_CANT_RETRIEVE_DN";

			equal 8406 : return "ERROR_DS_MISSING_SUPREF";

			equal 8407 : return "ERROR_DS_CANT_RETRIEVE_INSTANCE";

			equal 8408 : return "ERROR_DS_CODE_INCONSISTENCY";

			equal 8409 : return "ERROR_DS_DATABASE_ERROR";

			equal 8410 : return "ERROR_DS_GOVERNSID_MISSING";

			equal 8411 : return "ERROR_DS_MISSING_EXPECTED_ATT";

			equal 8412 : return "ERROR_DS_NCNAME_MISSING_CR_REF";

			equal 8413 : return "ERROR_DS_SECURITY_CHECKING_ERROR";

			equal 8414 : return "ERROR_DS_SCHEMA_NOT_LOADED";

			equal 8415 : return "ERROR_DS_SCHEMA_ALLOC_FAILED";

			equal 8416 : return "ERROR_DS_ATT_SCHEMA_REQ_SYNTAX";

			equal 8417 : return "ERROR_DS_GCVERIFY_ERROR";

			equal 8418 : return "ERROR_DS_DRA_SCHEMA_MISMATCH";

			equal 8419 : return "ERROR_DS_CANT_FIND_DSA_OBJ";

			equal 8420 : return "ERROR_DS_CANT_FIND_EXPECTED_NC";

			equal 8421 : return "ERROR_DS_CANT_FIND_NC_IN_CACHE";

			equal 8422 : return "ERROR_DS_CANT_RETRIEVE_CHILD";

			equal 8423 : return "ERROR_DS_SECURITY_ILLEGAL_MODIFY";

			equal 8424 : return "ERROR_DS_CANT_REPLACE_HIDDEN_REC";

			equal 8425 : return "ERROR_DS_BAD_HIERARCHY_FILE";

			equal 8426 : return "ERROR_DS_BUILD_HIERARCHY_TABLE_FAILED";

			equal 8427 : return "ERROR_DS_CONFIG_PARAM_MISSING";

			equal 8428 : return "ERROR_DS_COUNTING_AB_INDICES_FAILED";

			equal 8429 : return "ERROR_DS_HIERARCHY_TABLE_MALLOC_FAILED";

			equal 8430 : return "ERROR_DS_INTERNAL_FAILURE";

			equal 8431 : return "ERROR_DS_UNKNOWN_ERROR";

			equal 8432 : return "ERROR_DS_ROOT_REQUIRES_CLASS_TOP";

			equal 8433 : return "ERROR_DS_REFUSING_FSMO_ROLES";

			equal 8434 : return "ERROR_DS_MISSING_FSMO_SETTINGS";

			equal 8435 : return "ERROR_DS_UNABLE_TO_SURRENDER_ROLES";

			equal 8436 : return "ERROR_DS_DRA_GENERIC";

			equal 8437 : return "ERROR_DS_DRA_INVALID_PARAMETER";

			equal 8438 : return "ERROR_DS_DRA_BUSY";

			equal 8439 : return "ERROR_DS_DRA_BAD_DN";

			equal 8440 : return "ERROR_DS_DRA_BAD_NC";

			equal 8441 : return "ERROR_DS_DRA_DN_EXISTS";

			equal 8442 : return "ERROR_DS_DRA_INTERNAL_ERROR";

			equal 8443 : return "ERROR_DS_DRA_INCONSISTENT_DIT";

			equal 8444 : return "ERROR_DS_DRA_CONNECTION_FAILED";

			equal 8445 : return "ERROR_DS_DRA_BAD_INSTANCE_TYPE";

			equal 8446 : return "ERROR_DS_DRA_OUT_OF_MEM";

			equal 8447 : return "ERROR_DS_DRA_MAIL_PROBLEM";

			equal 8448 : return "ERROR_DS_DRA_REF_ALREADY_EXISTS";

			equal 8449 : return "ERROR_DS_DRA_REF_NOT_FOUND";

			equal 8450 : return "ERROR_DS_DRA_OBJ_IS_REP_SOURCE";

			equal 8451 : return "ERROR_DS_DRA_DB_ERROR";

			equal 8452 : return "ERROR_DS_DRA_NO_REPLICA";

			equal 8453 : return "ERROR_DS_DRA_ACCESS_DENIED";

			equal 8454 : return "ERROR_DS_DRA_NOT_SUPPORTED";

			equal 8455 : return "ERROR_DS_DRA_RPC_CANCELLED";

			equal 8456 : return "ERROR_DS_DRA_SOURCE_DISABLED";

			equal 8457 : return "ERROR_DS_DRA_SINK_DISABLED";

			equal 8458 : return "ERROR_DS_DRA_NAME_COLLISION";

			equal 8459 : return "ERROR_DS_DRA_SOURCE_REINSTALLED";

			equal 8460 : return "ERROR_DS_DRA_MISSING_PARENT";

			equal 8461 : return "ERROR_DS_DRA_PREEMPTED";

			equal 8462 : return "ERROR_DS_DRA_ABANDON_SYNC";

			equal 8463 : return "ERROR_DS_DRA_SHUTDOWN";

			equal 8464 : return "ERROR_DS_DRA_INCOMPATIBLE_PARTIAL_SET";

			equal 8465 : return "ERROR_DS_DRA_SOURCE_IS_PARTIAL_REPLICA";

			equal 8466 : return "ERROR_DS_DRA_EXTN_CONNECTION_FAILED";

			equal 8467 : return "ERROR_DS_INSTALL_SCHEMA_MISMATCH";

			equal 8468 : return "ERROR_DS_DUP_LINK_ID";

			equal 8469 : return "ERROR_DS_NAME_ERROR_RESOLVING";

			equal 8470 : return "ERROR_DS_NAME_ERROR_NOT_FOUND";

			equal 8471 : return "ERROR_DS_NAME_ERROR_NOT_UNIQUE";

			equal 8472 : return "ERROR_DS_NAME_ERROR_NO_MAPPING";

			equal 8473 : return "ERROR_DS_NAME_ERROR_DOMAIN_ONLY";

			equal 8474 : return "ERROR_DS_NAME_ERROR_NO_SYNTACTICAL_MAPPING";

			equal 8475 : return "ERROR_DS_CONSTRUCTED_ATT_MOD";

			equal 8476 : return "ERROR_DS_WRONG_OM_OBJ_CLASS";

			equal 8477 : return "ERROR_DS_DRA_REPL_PENDING";

			equal 8478 : return "ERROR_DS_DS_REQUIRED";

			equal 8479 : return "ERROR_DS_INVALID_LDAP_DISPLAY_NAME";

			equal 8480 : return "ERROR_DS_NON_BASE_SEARCH";

			equal 8481 : return "ERROR_DS_CANT_RETRIEVE_ATTS";

			equal 8482 : return "ERROR_DS_BACKLINK_WITHOUT_LINK";

			equal 8483 : return "ERROR_DS_EPOCH_MISMATCH";

			equal 8484 : return "ERROR_DS_SRC_NAME_MISMATCH";

			equal 8485 : return "ERROR_DS_SRC_AND_DST_NC_IDENTICAL";

			equal 8486 : return "ERROR_DS_DST_NC_MISMATCH";

			equal 8487 : return "ERROR_DS_NOT_AUTHORITIVE_FOR_DST_NC";

			equal 8488 : return "ERROR_DS_SRC_GUID_MISMATCH";

			equal 8489 : return "ERROR_DS_CANT_MOVE_DELETED_OBJECT";

			equal 8490 : return "ERROR_DS_PDC_OPERATION_IN_PROGRESS";

			equal 8491 : return "ERROR_DS_CROSS_DOMAIN_CLEANUP_REQD";

			equal 8492 : return "ERROR_DS_ILLEGAL_XDOM_MOVE_OPERATION";

			equal 8493 : return "ERROR_DS_CANT_WITH_ACCT_GROUP_MEMBERSHPS";

			equal 8494 : return "ERROR_DS_NC_MUST_HAVE_NC_PARENT";

			equal 8495 : return "ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE";

			equal 8496 : return "ERROR_DS_DST_DOMAIN_NOT_NATIVE";

			equal 8497 : return "ERROR_DS_MISSING_INFRASTRUCTURE_CONTAINER";

			equal 8498 : return "ERROR_DS_CANT_MOVE_ACCOUNT_GROUP";

			equal 8499 : return "ERROR_DS_CANT_MOVE_RESOURCE_GROUP";

			equal 8500 : return "ERROR_DS_INVALID_SEARCH_FLAG";

			equal 8501 : return "ERROR_DS_NO_TREE_DELETE_ABOVE_NC";

			equal 8502 : return "ERROR_DS_COULDNT_LOCK_TREE_FOR_DELETE";

			equal 8503 : return "ERROR_DS_COULDNT_IDENTIFY_OBJECTS_FOR_TREE_DELETE";

			equal 8504 : return "ERROR_DS_SAM_INIT_FAILURE";

			equal 8505 : return "ERROR_DS_SENSITIVE_GROUP_VIOLATION";

			equal 8506 : return "ERROR_DS_CANT_MOD_PRIMARYGROUPID";

			equal 8507 : return "ERROR_DS_ILLEGAL_BASE_SCHEMA_MOD";

			equal 8508 : return "ERROR_DS_NONSAFE_SCHEMA_CHANGE";

			equal 8509 : return "ERROR_DS_SCHEMA_UPDATE_DISALLOWED";

			equal 8510 : return "ERROR_DS_CANT_CREATE_UNDER_SCHEMA";

			equal 8511 : return "ERROR_DS_INSTALL_NO_SRC_SCH_VERSION";

			equal 8512 : return "ERROR_DS_INSTALL_NO_SCH_VERSION_IN_INIFILE";

			equal 8513 : return "ERROR_DS_INVALID_GROUP_TYPE";

			equal 8514 : return "ERROR_DS_NO_NEST_GLOBALGROUP_IN_MIXEDDOMAIN";

			equal 8515 : return "ERROR_DS_NO_NEST_LOCALGROUP_IN_MIXEDDOMAIN";

			equal 8516 : return "ERROR_DS_GLOBAL_CANT_HAVE_LOCAL_MEMBER";

			equal 8517 : return "ERROR_DS_GLOBAL_CANT_HAVE_UNIVERSAL_MEMBER";

			equal 8518 : return "ERROR_DS_UNIVERSAL_CANT_HAVE_LOCAL_MEMBER";

			equal 8519 : return "ERROR_DS_GLOBAL_CANT_HAVE_CROSSDOMAIN_MEMBER";

			equal 8520 : return "ERROR_DS_LOCAL_CANT_HAVE_CROSSDOMAIN_LOCAL_MEMBER";

			equal 8521 : return "ERROR_DS_HAVE_PRIMARY_MEMBERS";

			equal 8522 : return "ERROR_DS_STRING_SD_CONVERSION_FAILED";

			equal 8523 : return "ERROR_DS_NAMING_MASTER_GC";

			equal 8524 : return "ERROR_DS_DNS_LOOKUP_FAILURE";

			equal 8525 : return "ERROR_DS_COULDNT_UPDATE_SPNS";

			equal 8526 : return "ERROR_DS_CANT_RETRIEVE_SD";

			equal 8527 : return "ERROR_DS_KEY_NOT_UNIQUE";

			equal 8528 : return "ERROR_DS_WRONG_LINKED_ATT_SYNTAX";

			equal 8529 : return "ERROR_DS_SAM_NEED_BOOTKEY_PASSWORD";

			equal 8530 : return "ERROR_DS_SAM_NEED_BOOTKEY_FLOPPY";

			equal 8531 : return "ERROR_DS_CANT_START";

			equal 8532 : return "ERROR_DS_INIT_FAILURE";

			equal 8533 : return "ERROR_DS_NO_PKT_PRIVACY_ON_CONNECTION";

			equal 8534 : return "ERROR_DS_SOURCE_DOMAIN_IN_FOREST";

			equal 8535 : return "ERROR_DS_DESTINATION_DOMAIN_NOT_IN_FOREST";

			equal 8536 : return "ERROR_DS_DESTINATION_AUDITING_NOT_ENABLED";

			equal 8537 : return "ERROR_DS_CANT_FIND_DC_FOR_SRC_DOMAIN";

			equal 8538 : return "ERROR_DS_SRC_OBJ_NOT_GROUP_OR_USER";

			equal 8539 : return "ERROR_DS_SRC_SID_EXISTS_IN_FOREST";

			equal 8540 : return "ERROR_DS_SRC_AND_DST_OBJECT_CLASS_MISMATCH";

			equal 8541 : return "ERROR_SAM_INIT_FAILURE";

			equal 8542 : return "ERROR_DS_DRA_SCHEMA_INFO_SHIP";

			equal 8543 : return "ERROR_DS_DRA_SCHEMA_CONFLICT";

			equal 8544 : return "ERROR_DS_DRA_EARLIER_SCHEMA_CONFLICT";

			equal 8545 : return "ERROR_DS_DRA_OBJ_NC_MISMATCH";

			equal 8546 : return "ERROR_DS_NC_STILL_HAS_DSAS";

			equal 8547 : return "ERROR_DS_GC_REQUIRED";

			equal 8548 : return "ERROR_DS_LOCAL_MEMBER_OF_LOCAL_ONLY";

			equal 8549 : return "ERROR_DS_NO_FPO_IN_UNIVERSAL_GROUPS";

			equal 8550 : return "ERROR_DS_CANT_ADD_TO_GC";

			equal 8551 : return "ERROR_DS_NO_CHECKPOINT_WITH_PDC";

			equal 8552 : return "ERROR_DS_SOURCE_AUDITING_NOT_ENABLED";

			equal 8553 : return "ERROR_DS_CANT_CREATE_IN_NONDOMAIN_NC";

			equal 8554 : return "ERROR_DS_INVALID_NAME_FOR_SPN";

			equal 8555 : return "ERROR_DS_FILTER_USES_CONTRUCTED_ATTRS";

			equal 8556 : return "ERROR_DS_UNICODEPWD_NOT_IN_QUOTES";

			equal 8557 : return "ERROR_DS_MACHINE_ACCOUNT_QUOTA_EXCEEDED";

			equal 8558 : return "ERROR_DS_MUST_BE_RUN_ON_DST_DC";

			equal 8559 : return "ERROR_DS_SRC_DC_MUST_BE_SP4_OR_GREATER";

			equal 8560 : return "ERROR_DS_CANT_TREE_DELETE_CRITICAL_OBJ";

			equal 8561 : return "ERROR_DS_INIT_FAILURE_CONSOLE";

			equal 8562 : return "ERROR_DS_SAM_INIT_FAILURE_CONSOLE";

			equal 8563 : return "ERROR_DS_FOREST_VERSION_TOO_HIGH";

			equal 8564 : return "ERROR_DS_DOMAIN_VERSION_TOO_HIGH";

			equal 8565 : return "ERROR_DS_FOREST_VERSION_TOO_LOW";

			equal 8566 : return "ERROR_DS_DOMAIN_VERSION_TOO_LOW";

			equal 8567 : return "ERROR_DS_INCOMPATIBLE_VERSION";

			equal 8568 : return "ERROR_DS_LOW_DSA_VERSION";

			equal 8569 : return "ERROR_DS_NO_BEHAVIOR_VERSION_IN_MIXEDDOMAIN";

			equal 8570 : return "ERROR_DS_NOT_SUPPORTED_SORT_ORDER";

			equal 8571 : return "ERROR_DS_NAME_NOT_UNIQUE";

			equal 8572 : return "ERROR_DS_MACHINE_ACCOUNT_CREATED_PRENT4";

			equal 8573 : return "ERROR_DS_OUT_OF_VERSION_STORE";

			equal 8574 : return "ERROR_DS_INCOMPATIBLE_CONTROLS_USED";

			equal 8575 : return "ERROR_DS_NO_REF_DOMAIN";

			equal 8576 : return "ERROR_DS_RESERVED_LINK_ID";

			equal 8577 : return "ERROR_DS_LINK_ID_NOT_AVAILABLE";

			equal 8578 : return "ERROR_DS_AG_CANT_HAVE_UNIVERSAL_MEMBER";

			equal 8579 : return "ERROR_DS_MODIFYDN_DISALLOWED_BY_INSTANCE_TYPE";

			equal 8580 : return "ERROR_DS_NO_OBJECT_MOVE_IN_SCHEMA_NC";

			equal 8581 : return "ERROR_DS_MODIFYDN_DISALLOWED_BY_FLAG";

			equal 8582 : return "ERROR_DS_MODIFYDN_WRONG_GRANDPARENT";

			equal 8583 : return "ERROR_DS_NAME_ERROR_TRUST_REFERRAL";

			equal 8584 : return "ERROR_NOT_SUPPORTED_ON_STANDARD_SERVER";

			equal 8585 : return "ERROR_DS_CANT_ACCESS_REMOTE_PART_OF_AD";

			equal 8586 : return "ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE_V2";

			equal 8587 : return "ERROR_DS_THREAD_LIMIT_EXCEEDED";

			equal 8588 : return "ERROR_DS_NOT_CLOSEST";

			equal 8589 : return "ERROR_DS_CANT_DERIVE_SPN_WITHOUT_SERVER_REF";

			equal 8590 : return "ERROR_DS_SINGLE_USER_MODE_FAILED";

			equal 8591 : return "ERROR_DS_NTDSCRIPT_SYNTAX_ERROR";

			equal 8592 : return "ERROR_DS_NTDSCRIPT_PROCESS_ERROR";

			equal 8593 : return "ERROR_DS_DIFFERENT_REPL_EPOCHS";

			equal 8594 : return "ERROR_DS_DRS_EXTENSIONS_CHANGED";

			equal 8595 : return "ERROR_DS_REPLICA_SET_CHANGE_NOT_ALLOWED_ON_DISABLED_CR";

			equal 8596 : return "ERROR_DS_NO_MSDS_INTID";

			equal 8597 : return "ERROR_DS_DUP_MSDS_INTID";

			equal 8598 : return "ERROR_DS_EXISTS_IN_RDNATTID";

			equal 8599 : return "ERROR_DS_AUTHORIZATION_FAILED";

			equal 8600 : return "ERROR_DS_INVALID_SCRIPT";

			equal 8601 : return "ERROR_DS_REMOTE_CROSSREF_OP_FAILED";

			equal 8602 : return "ERROR_DS_CROSS_REF_BUSY";

			equal 8603 : return "ERROR_DS_CANT_DERIVE_SPN_FOR_DELETED_DOMAIN";

			equal 8604 : return "ERROR_DS_CANT_DEMOTE_WITH_WRITEABLE_NC";

			equal 8605 : return "ERROR_DS_DUPLICATE_ID_FOUND";

			equal 8606 : return "ERROR_DS_INSUFFICIENT_ATTR_TO_CREATE_OBJECT";

			equal 8607 : return "ERROR_DS_GROUP_CONVERSION_ERROR";

			equal 8608 : return "ERROR_DS_CANT_MOVE_APP_BASIC_GROUP";

			equal 8609 : return "ERROR_DS_CANT_MOVE_APP_QUERY_GROUP";

			equal 8610 : return "ERROR_DS_ROLE_NOT_VERIFIED";

			equal 8611 : return "ERROR_DS_WKO_CONTAINER_CANNOT_BE_SPECIAL";

			equal 8612 : return "ERROR_DS_DOMAIN_RENAME_IN_PROGRESS";

			equal 8613 : return "ERROR_DS_EXISTING_AD_CHILD_NC";

			equal 8614 : return "ERROR_DS_REPL_LIFETIME_EXCEEDED";

			equal 8615 : return "ERROR_DS_DISALLOWED_IN_SYSTEM_CONTAINER";

			equal 8616 : return "ERROR_DS_LDAP_SEND_QUEUE_FULL";

			equal 8617 : return "ERROR_DS_DRA_OUT_SCHEDULE_WINDOW";

			equal 8618 : return "ERROR_DS_POLICY_NOT_KNOWN";

			equal 8619 : return "ERROR_NO_SITE_SETTINGS_OBJECT";

			equal 8620 : return "ERROR_NO_SECRETS";

			equal 8621 : return "ERROR_NO_WRITABLE_DC_FOUND";

			equal 8622 : return "ERROR_DS_NO_SERVER_OBJECT";

			equal 8623 : return "ERROR_DS_NO_NTDSA_OBJECT";

			equal 8624 : return "ERROR_DS_NON_ASQ_SEARCH";

			equal 8625 : return "ERROR_DS_AUDIT_FAILURE";

			equal 8626 : return "ERROR_DS_INVALID_SEARCH_FLAG_SUBTREE";

			equal 8627 : return "ERROR_DS_INVALID_SEARCH_FLAG_TUPLE";

			equal 8628 : return "ERROR_DS_HIERARCHY_TABLE_TOO_DEEP";

			equal 8629 : return "ERROR_DS_DRA_CORRUPT_UTD_VECTOR";

			equal 8630 : return "ERROR_DS_DRA_SECRETS_DENIED";

			equal 8631 : return "ERROR_DS_RESERVED_MAPI_ID";

			equal 8632 : return "ERROR_DS_MAPI_ID_NOT_AVAILABLE";

			equal 8633 : return "ERROR_DS_DRA_MISSING_KRBTGT_SECRET";

			equal 8634 : return "ERROR_DS_DOMAIN_NAME_EXISTS_IN_FOREST";

			equal 8635 : return "ERROR_DS_FLAT_NAME_EXISTS_IN_FOREST";

			equal 8636 : return "ERROR_INVALID_USER_PRINCIPAL_NAME";

			equal 8637 : return "ERROR_DS_OID_MAPPED_GROUP_CANT_HAVE_MEMBERS";

			equal 8638 : return "ERROR_DS_OID_NOT_FOUND";

			equal 8639 : return "ERROR_DS_DRA_RECYCLED_TARGET";

			equal 8640 : return "ERROR_DS_DISALLOWED_NC_REDIRECT";

			equal 8641 : return "ERROR_DS_HIGH_ADLDS_FFL";

			equal 8642 : return "ERROR_DS_HIGH_DSA_VERSION";

			equal 8643 : return "ERROR_DS_LOW_ADLDS_FFL";

			equal 8644 : return "ERROR_DOMAIN_SID_SAME_AS_LOCAL_WORKSTATION";

			equal 8645 : return "ERROR_DS_UNDELETE_SAM_VALIDATION_FAILED";

			equal 8646 : return "ERROR_INCORRECT_ACCOUNT_TYPE";

			//------------------------------------------------------------------------

			equal 9001 : return "DNS_ERROR_RCODE_FORMAT_ERROR";

			equal 9002 : return "DNS_ERROR_RCODE_SERVER_FAILURE";

			equal 9003 : return "DNS_ERROR_RCODE_NAME_ERROR";

			equal 9004 : return "DNS_ERROR_RCODE_NOT_IMPLEMENTED";

			equal 9005 : return "DNS_ERROR_RCODE_REFUSED";

			equal 9006 : return "DNS_ERROR_RCODE_YXDOMAIN";

			equal 9007 : return "DNS_ERROR_RCODE_YXRRSET";

			equal 9008 : return "DNS_ERROR_RCODE_NXRRSET";

			equal 9009 : return "DNS_ERROR_RCODE_NOTAUTH";

			equal 9010 : return "DNS_ERROR_RCODE_NOTZONE";

			equal 9016 : return "DNS_ERROR_RCODE_BADSIG";

			equal 9017 : return "DNS_ERROR_RCODE_BADKEY";

			equal 9018 : return "DNS_ERROR_RCODE_BADTIME";

			equal 9101 : return "DNS_ERROR_KEYMASTER_REQUIRED";

			equal 9102 : return "DNS_ERROR_NOT_ALLOWED_ON_SIGNED_ZONE";

			equal 9103 : return "DNS_ERROR_NSEC3_INCOMPATIBLE_WITH_RSA_SHA1";

			equal 9104 : return "DNS_ERROR_NOT_ENOUGH_SIGNING_KEY_DESCRIPTORS";

			equal 9105 : return "DNS_ERROR_UNSUPPORTED_ALGORITHM";

			equal 9106 : return "DNS_ERROR_INVALID_KEY_SIZE";

			equal 9107 : return "DNS_ERROR_SIGNING_KEY_NOT_ACCESSIBLE";

			equal 9108 : return "DNS_ERROR_KSP_DOES_NOT_SUPPORT_PROTECTION";

			equal 9109 : return "DNS_ERROR_UNEXPECTED_DATA_PROTECTION_ERROR";

			equal 9110 : return "DNS_ERROR_UNEXPECTED_CNG_ERROR";

			equal 9111 : return "DNS_ERROR_UNKNOWN_SIGNING_PARAMETER_VERSION";

			equal 9112 : return "DNS_ERROR_KSP_NOT_ACCESSIBLE";

			equal 9113 : return "DNS_ERROR_TOO_MANY_SKDS";

			equal 9114 : return "DNS_ERROR_INVALID_ROLLOVER_PERIOD";

			equal 9115 : return "DNS_ERROR_INVALID_INITIAL_ROLLOVER_OFFSET";

			equal 9116 : return "DNS_ERROR_ROLLOVER_IN_PROGRESS";

			equal 9117 : return "DNS_ERROR_STANDBY_KEY_NOT_PRESENT";

			equal 9118 : return "DNS_ERROR_NOT_ALLOWED_ON_ZSK";

			equal 9119 : return "DNS_ERROR_NOT_ALLOWED_ON_ACTIVE_SKD";

			equal 9120 : return "DNS_ERROR_ROLLOVER_ALREADY_QUEUED";

			equal 9121 : return "DNS_ERROR_NOT_ALLOWED_ON_UNSIGNED_ZONE";

			equal 9122 : return "DNS_ERROR_BAD_KEYMASTER";

			equal 9123 : return "DNS_ERROR_INVALID_SIGNATURE_VALIDITY_PERIOD";

			equal 9124 : return "DNS_ERROR_INVALID_NSEC3_ITERATION_COUNT";

			equal 9125 : return "DNS_ERROR_DNSSEC_IS_DISABLED";

			equal 9126 : return "DNS_ERROR_INVALID_XML";

			equal 9127 : return "DNS_ERROR_NO_VALID_TRUST_ANCHORS";

			equal 9128 : return "DNS_ERROR_ROLLOVER_NOT_POKEABLE";

			equal 9129 : return "DNS_ERROR_NSEC3_NAME_COLLISION";

			equal 9130 : return "DNS_ERROR_NSEC_INCOMPATIBLE_WITH_NSEC3_RSA_SHA1";

			equal 9501 : return "DNS_INFO_NO_RECORDS";

			equal 9502 : return "DNS_ERROR_BAD_PACKET";

			equal 9503 : return "DNS_ERROR_NO_PACKET";

			equal 9504 : return "DNS_ERROR_RCODE";

			equal 9505 : return "DNS_ERROR_UNSECURE_PACKET";

			equal 9506 : return "DNS_REQUEST_PENDING";

			equal 9551 : return "DNS_ERROR_INVALID_TYPE";

			equal 9552 : return "DNS_ERROR_INVALID_IP_ADDRESS";

			equal 9553 : return "DNS_ERROR_INVALID_PROPERTY";

			equal 9554 : return "DNS_ERROR_TRY_AGAIN_LATER";

			equal 9555 : return "DNS_ERROR_NOT_UNIQUE";

			equal 9556 : return "DNS_ERROR_NON_RFC_NAME";

			equal 9557 : return "DNS_STATUS_FQDN";

			equal 9558 : return "DNS_STATUS_DOTTED_NAME";

			equal 9559 : return "DNS_STATUS_SINGLE_PART_NAME";

			equal 9560 : return "DNS_ERROR_INVALID_NAME_CHAR";

			equal 9561 : return "DNS_ERROR_NUMERIC_NAME";

			equal 9562 : return "DNS_ERROR_NOT_ALLOWED_ON_ROOT_SERVER";

			equal 9563 : return "DNS_ERROR_NOT_ALLOWED_UNDER_DELEGATION";

			equal 9564 : return "DNS_ERROR_CANNOT_FIND_ROOT_HINTS";

			equal 9565 : return "DNS_ERROR_INCONSISTENT_ROOT_HINTS";

			equal 9566 : return "DNS_ERROR_DWORD_VALUE_TOO_SMALL";

			equal 9567 : return "DNS_ERROR_DWORD_VALUE_TOO_LARGE";

			equal 9568 : return "DNS_ERROR_BACKGROUND_LOADING";

			equal 9569 : return "DNS_ERROR_NOT_ALLOWED_ON_RODC";

			equal 9570 : return "DNS_ERROR_NOT_ALLOWED_UNDER_DNAME";

			equal 9571 : return "DNS_ERROR_DELEGATION_REQUIRED";

			equal 9572 : return "DNS_ERROR_INVALID_POLICY_TABLE";

			equal 9601 : return "DNS_ERROR_ZONE_DOES_NOT_EXIST";

			equal 9602 : return "DNS_ERROR_NO_ZONE_INFO";

			equal 9603 : return "DNS_ERROR_INVALID_ZONE_OPERATION";

			equal 9604 : return "DNS_ERROR_ZONE_CONFIGURATION_ERROR";

			equal 9605 : return "DNS_ERROR_ZONE_HAS_NO_SOA_RECORD";

			equal 9606 : return "DNS_ERROR_ZONE_HAS_NO_NS_RECORDS";

			equal 9607 : return "DNS_ERROR_ZONE_LOCKED";

			equal 9608 : return "DNS_ERROR_ZONE_CREATION_FAILED";

			equal 9609 : return "DNS_ERROR_ZONE_ALREADY_EXISTS";

			equal 9610 : return "DNS_ERROR_AUTOZONE_ALREADY_EXISTS";

			equal 9611 : return "DNS_ERROR_INVALID_ZONE_TYPE";

			equal 9612 : return "DNS_ERROR_SECONDARY_REQUIRES_MASTER_IP";

			equal 9613 : return "DNS_ERROR_ZONE_NOT_SECONDARY";

			equal 9614 : return "DNS_ERROR_NEED_SECONDARY_ADDRESSES";

			equal 9615 : return "DNS_ERROR_WINS_INIT_FAILED";

			equal 9616 : return "DNS_ERROR_NEED_WINS_SERVERS";

			equal 9617 : return "DNS_ERROR_NBSTAT_INIT_FAILED";

			equal 9618 : return "DNS_ERROR_SOA_DELETE_INVALID";

			equal 9619 : return "DNS_ERROR_FORWARDER_ALREADY_EXISTS";

			equal 9620 : return "DNS_ERROR_ZONE_REQUIRES_MASTER_IP";

			equal 9621 : return "DNS_ERROR_ZONE_IS_SHUTDOWN";

			equal 9622 : return "DNS_ERROR_ZONE_LOCKED_FOR_SIGNING";

			equal 9651 : return "DNS_ERROR_PRIMARY_REQUIRES_DATAFILE";

			equal 9652 : return "DNS_ERROR_INVALID_DATAFILE_NAME";

			equal 9653 : return "DNS_ERROR_DATAFILE_OPEN_FAILURE";

			equal 9654 : return "DNS_ERROR_FILE_WRITEBACK_FAILED";

			equal 9655 : return "DNS_ERROR_DATAFILE_PARSING";

			equal 9701 : return "DNS_ERROR_RECORD_DOES_NOT_EXIST";

			equal 9702 : return "DNS_ERROR_RECORD_FORMAT";

			equal 9703 : return "DNS_ERROR_NODE_CREATION_FAILED";

			equal 9704 : return "DNS_ERROR_UNKNOWN_RECORD_TYPE";

			equal 9705 : return "DNS_ERROR_RECORD_TIMED_OUT";

			equal 9706 : return "DNS_ERROR_NAME_NOT_IN_ZONE";

			equal 9707 : return "DNS_ERROR_CNAME_LOOP";

			equal 9708 : return "DNS_ERROR_NODE_IS_CNAME";

			equal 9709 : return "DNS_ERROR_CNAME_COLLISION";

			equal 9710 : return "DNS_ERROR_RECORD_ONLY_AT_ZONE_ROOT";

			equal 9711 : return "DNS_ERROR_RECORD_ALREADY_EXISTS";

			equal 9712 : return "DNS_ERROR_SECONDARY_DATA";

			equal 9713 : return "DNS_ERROR_NO_CREATE_CACHE_DATA";

			equal 9714 : return "DNS_ERROR_NAME_DOES_NOT_EXIST";

			equal 9715 : return "DNS_WARNING_PTR_CREATE_FAILED";

			equal 9716 : return "DNS_WARNING_DOMAIN_UNDELETED";

			equal 9717 : return "DNS_ERROR_DS_UNAVAILABLE";

			equal 9718 : return "DNS_ERROR_DS_ZONE_ALREADY_EXISTS";

			equal 9719 : return "DNS_ERROR_NO_BOOTFILE_IF_DS_ZONE";

			equal 9720 : return "DNS_ERROR_NODE_IS_DNAME";

			equal 9721 : return "DNS_ERROR_DNAME_COLLISION";

			equal 9722 : return "DNS_ERROR_ALIAS_LOOP";

			equal 9751 : return "DNS_INFO_AXFR_COMPLETE";

			equal 9752 : return "DNS_ERROR_AXFR";

			equal 9753 : return "DNS_INFO_ADDED_LOCAL_WINS";

			equal 9801 : return "DNS_STATUS_CONTINUE_NEEDED";

			equal 9851 : return "DNS_ERROR_NO_TCPIP";

			equal 9852 : return "DNS_ERROR_NO_DNS_SERVERS";

			equal 9901 : return "DNS_ERROR_DP_DOES_NOT_EXIST";

			equal 9902 : return "DNS_ERROR_DP_ALREADY_EXISTS";

			equal 9903 : return "DNS_ERROR_DP_NOT_ENLISTED";

			equal 9904 : return "DNS_ERROR_DP_ALREADY_ENLISTED";

			equal 9905 : return "DNS_ERROR_DP_NOT_AVAILABLE";

			equal 9906 : return "DNS_ERROR_DP_FSMO_ERROR";

			equal 10004 : return "WSAEINTR";

			equal 10009 : return "WSAEBADF";

			equal 10013 : return "WSAEACCES";

			equal 10014 : return "WSAEFAULT";

			equal 10022 : return "WSAEINVAL";

			equal 10024 : return "WSAEMFILE";

			equal 10035 : return "WSAEWOULDBLOCK";

			equal 10036 : return "WSAEINPROGRESS";

			equal 10037 : return "WSAEALREADY";

			equal 10038 : return "WSAENOTSOCK";

			equal 10039 : return "WSAEDESTADDRREQ";

			equal 10040 : return "WSAEMSGSIZE";

			equal 10041 : return "WSAEPROTOTYPE";

			equal 10042 : return "WSAENOPROTOOPT";

			equal 10043 : return "WSAEPROTONOSUPPORT";

			equal 10044 : return "WSAESOCKTNOSUPPORT";

			equal 10045 : return "WSAEOPNOTSUPP";

			equal 10046 : return "WSAEPFNOSUPPORT";

			equal 10047 : return "WSAEAFNOSUPPORT";

			equal 10048 : return "WSAEADDRINUSE";

			equal 10049 : return "WSAEADDRNOTAVAIL";

			equal 10050 : return "WSAENETDOWN";

			equal 10051 : return "WSAENETUNREACH";

			equal 10052 : return "WSAENETRESET";

			equal 10053 : return "WSAECONNABORTED";

			equal 10054 : return "WSAECONNRESET";

			equal 10055 : return "WSAENOBUFS";

			equal 10056 : return "WSAEISCONN";

			equal 10057 : return "WSAENOTCONN";

			equal 10058 : return "WSAESHUTDOWN";

			equal 10059 : return "WSAETOOMANYREFS";

			equal 10060 : return "WSAETIMEDOUT";

			equal 10061 : return "WSAECONNREFUSED";

			equal 10062 : return "WSAELOOP";

			equal 10063 : return "WSAENAMETOOLONG";

			equal 10064 : return "WSAEHOSTDOWN";

			equal 10065 : return "WSAEHOSTUNREACH";

			equal 10066 : return "WSAENOTEMPTY";

			equal 10067 : return "WSAEPROCLIM";

			equal 10068 : return "WSAEUSERS";

			equal 10069 : return "WSAEDQUOT";

			equal 10070 : return "WSAESTALE";

			equal 10071 : return "WSAEREMOTE";

			equal 10091 : return "WSASYSNOTREADY";

			equal 10092 : return "WSAVERNOTSUPPORTED";

			equal 10093 : return "WSANOTINITIALISED";

			equal 10101 : return "WSAEDISCON";

			equal 10102 : return "WSAENOMORE";

			equal 10103 : return "WSAECANCELLED";

			equal 10104 : return "WSAEINVALIDPROCTABLE";

			equal 10105 : return "WSAEINVALIDPROVIDER";

			equal 10106 : return "WSAEPROVIDERFAILEDINIT";

			equal 10107 : return "WSASYSCALLFAILURE";

			equal 10108 : return "WSASERVICE_NOT_FOUND";

			equal 10109 : return "WSATYPE_NOT_FOUND";

			equal 10110 : return "WSA_E_NO_MORE";

			equal 10111 : return "WSA_E_CANCELLED";

			equal 10112 : return "WSAEREFUSED";

			equal 11001 : return "WSAHOST_NOT_FOUND";

			equal 11002 : return "WSATRY_AGAIN";

			equal 11003 : return "WSANO_RECOVERY";

			equal 11004 : return "WSANO_DATA";

			equal 11005 : return "WSA_QOS_RECEIVERS";

			equal 11006 : return "WSA_QOS_SENDERS";

			equal 11007 : return "WSA_QOS_NO_SENDERS";

			equal 11008 : return "WSA_QOS_NO_RECEIVERS";

			equal 11009 : return "WSA_QOS_REQUEST_CONFIRMED";

			equal 11010 : return "WSA_QOS_ADMISSION_FAILURE";

			equal 11011 : return "WSA_QOS_POLICY_FAILURE";

			equal 11012 : return "WSA_QOS_BAD_STYLE";

			equal 11013 : return "WSA_QOS_BAD_OBJECT";

			equal 11014 : return "WSA_QOS_TRAFFIC_CTRL_ERROR";

			equal 11015 : return "WSA_QOS_GENERIC_ERROR";

			equal 11016 : return "WSA_QOS_ESERVICETYPE";

			equal 11017 : return "WSA_QOS_EFLOWSPEC";

			equal 11018 : return "WSA_QOS_EPROVSPECBUF";

			equal 11019 : return "WSA_QOS_EFILTERSTYLE";

			equal 11020 : return "WSA_QOS_EFILTERTYPE";

			equal 11021 : return "WSA_QOS_EFILTERCOUNT";

			equal 11022 : return "WSA_QOS_EOBJLENGTH";

			equal 11023 : return "WSA_QOS_EFLOWCOUNT";

			equal 11024 : return "WSA_QOS_EUNKOWNPSOBJ";

			equal 11025 : return "WSA_QOS_EPOLICYOBJ";

			equal 11026 : return "WSA_QOS_EFLOWDESC";

			equal 11027 : return "WSA_QOS_EPSFLOWSPEC";

			equal 11028 : return "WSA_QOS_EPSFILTERSPEC";

			equal 11029 : return "WSA_QOS_ESDMODEOBJ";

			equal 11030 : return "WSA_QOS_ESHAPERATEOBJ";

			equal 11031 : return "WSA_QOS_RESERVED_PETYPE";

			equal 11032 : return "WSA_SECURE_HOST_NOT_FOUND";

			equal 11033 : return "WSA_IPSEC_NAME_POLICY_ERROR";

			//------------------------------------------------------------------------

			equal 13000 : return "ERROR_IPSEC_QM_POLICY_EXISTS";

			equal 13001 : return "ERROR_IPSEC_QM_POLICY_NOT_FOUND";

			equal 13002 : return "ERROR_IPSEC_QM_POLICY_IN_USE";

			equal 13003 : return "ERROR_IPSEC_MM_POLICY_EXISTS";

			equal 13004 : return "ERROR_IPSEC_MM_POLICY_NOT_FOUND";

			equal 13005 : return "ERROR_IPSEC_MM_POLICY_IN_USE";

			equal 13006 : return "ERROR_IPSEC_MM_FILTER_EXISTS";

			equal 13007 : return "ERROR_IPSEC_MM_FILTER_NOT_FOUND";

			equal 13008 : return "ERROR_IPSEC_TRANSPORT_FILTER_EXISTS";

			equal 13009 : return "ERROR_IPSEC_TRANSPORT_FILTER_NOT_FOUND";

			equal 13010 : return "ERROR_IPSEC_MM_AUTH_EXISTS";

			equal 13011 : return "ERROR_IPSEC_MM_AUTH_NOT_FOUND";

			equal 13012 : return "ERROR_IPSEC_MM_AUTH_IN_USE";

			equal 13013 : return "ERROR_IPSEC_DEFAULT_MM_POLICY_NOT_FOUND";

			equal 13014 : return "ERROR_IPSEC_DEFAULT_MM_AUTH_NOT_FOUND";

			equal 13015 : return "ERROR_IPSEC_DEFAULT_QM_POLICY_NOT_FOUND";

			equal 13016 : return "ERROR_IPSEC_TUNNEL_FILTER_EXISTS";

			equal 13017 : return "ERROR_IPSEC_TUNNEL_FILTER_NOT_FOUND";

			equal 13018 : return "ERROR_IPSEC_MM_FILTER_PENDING_DELETION";

			equal 13019 : return "ERROR_IPSEC_TRANSPORT_FILTER_PENDING_DELETION";

			equal 13020 : return "ERROR_IPSEC_TUNNEL_FILTER_PENDING_DELETION";

			equal 13021 : return "ERROR_IPSEC_MM_POLICY_PENDING_DELETION";

			equal 13022 : return "ERROR_IPSEC_MM_AUTH_PENDING_DELETION";

			equal 13023 : return "ERROR_IPSEC_QM_POLICY_PENDING_DELETION";

			equal 13024 : return "WARNING_IPSEC_MM_POLICY_PRUNED";

			equal 13025 : return "WARNING_IPSEC_QM_POLICY_PRUNED";

			equal 13800 : return "ERROR_IPSEC_IKE_NEG_STATUS_BEGIN";

			equal 13801 : return "ERROR_IPSEC_IKE_AUTH_FAIL";

			equal 13802 : return "ERROR_IPSEC_IKE_ATTRIB_FAIL";

			equal 13803 : return "ERROR_IPSEC_IKE_NEGOTIATION_PENDING";

			equal 13804 : return "ERROR_IPSEC_IKE_GENERAL_PROCESSING_ERROR";

			equal 13805 : return "ERROR_IPSEC_IKE_TIMED_OUT";

			equal 13806 : return "ERROR_IPSEC_IKE_NO_CERT";

			equal 13807 : return "ERROR_IPSEC_IKE_SA_DELETED";

			equal 13808 : return "ERROR_IPSEC_IKE_SA_REAPED";

			equal 13809 : return "ERROR_IPSEC_IKE_MM_ACQUIRE_DROP";

			equal 13810 : return "ERROR_IPSEC_IKE_QM_ACQUIRE_DROP";

			equal 13811 : return "ERROR_IPSEC_IKE_QUEUE_DROP_MM";

			equal 13812 : return "ERROR_IPSEC_IKE_QUEUE_DROP_NO_MM";

			equal 13813 : return "ERROR_IPSEC_IKE_DROP_NO_RESPONSE";

			equal 13814 : return "ERROR_IPSEC_IKE_MM_DELAY_DROP";

			equal 13815 : return "ERROR_IPSEC_IKE_QM_DELAY_DROP";

			equal 13816 : return "ERROR_IPSEC_IKE_ERROR";

			equal 13817 : return "ERROR_IPSEC_IKE_CRL_FAILED";

			equal 13818 : return "ERROR_IPSEC_IKE_INVALID_KEY_USAGE";

			equal 13819 : return "ERROR_IPSEC_IKE_INVALID_CERT_TYPE";

			equal 13820 : return "ERROR_IPSEC_IKE_NO_PRIVATE_KEY";

			equal 13821 : return "ERROR_IPSEC_IKE_SIMULTANEOUS_REKEY";

			equal 13822 : return "ERROR_IPSEC_IKE_DH_FAIL";

			equal 13823 : return "ERROR_IPSEC_IKE_CRITICAL_PAYLOAD_NOT_RECOGNIZED";

			equal 13824 : return "ERROR_IPSEC_IKE_INVALID_HEADER";

			equal 13825 : return "ERROR_IPSEC_IKE_NO_POLICY";

			equal 13826 : return "ERROR_IPSEC_IKE_INVALID_SIGNATURE";

			equal 13827 : return "ERROR_IPSEC_IKE_KERBEROS_ERROR";

			equal 13828 : return "ERROR_IPSEC_IKE_NO_PUBLIC_KEY";

			equal 13829 : return "ERROR_IPSEC_IKE_PROCESS_ERR";

			equal 13830 : return "ERROR_IPSEC_IKE_PROCESS_ERR_SA";

			equal 13831 : return "ERROR_IPSEC_IKE_PROCESS_ERR_PROP";

			equal 13832 : return "ERROR_IPSEC_IKE_PROCESS_ERR_TRANS";

			equal 13833 : return "ERROR_IPSEC_IKE_PROCESS_ERR_KE";

			equal 13834 : return "ERROR_IPSEC_IKE_PROCESS_ERR_ID";

			equal 13835 : return "ERROR_IPSEC_IKE_PROCESS_ERR_CERT";

			equal 13836 : return "ERROR_IPSEC_IKE_PROCESS_ERR_CERT_REQ";

			equal 13837 : return "ERROR_IPSEC_IKE_PROCESS_ERR_HASH";

			equal 13838 : return "ERROR_IPSEC_IKE_PROCESS_ERR_SIG";

			equal 13839 : return "ERROR_IPSEC_IKE_PROCESS_ERR_NONCE";

			equal 13840 : return "ERROR_IPSEC_IKE_PROCESS_ERR_NOTIFY";

			equal 13841 : return "ERROR_IPSEC_IKE_PROCESS_ERR_DELETE";

			equal 13842 : return "ERROR_IPSEC_IKE_PROCESS_ERR_VENDOR";

			equal 13843 : return "ERROR_IPSEC_IKE_INVALID_PAYLOAD";

			equal 13844 : return "ERROR_IPSEC_IKE_LOAD_SOFT_SA";

			equal 13845 : return "ERROR_IPSEC_IKE_SOFT_SA_TORN_DOWN";

			equal 13846 : return "ERROR_IPSEC_IKE_INVALID_COOKIE";

			equal 13847 : return "ERROR_IPSEC_IKE_NO_PEER_CERT";

			equal 13848 : return "ERROR_IPSEC_IKE_PEER_CRL_FAILED";

			equal 13849 : return "ERROR_IPSEC_IKE_POLICY_CHANGE";

			equal 13850 : return "ERROR_IPSEC_IKE_NO_MM_POLICY";

			equal 13851 : return "ERROR_IPSEC_IKE_NOTCBPRIV";

			equal 13852 : return "ERROR_IPSEC_IKE_SECLOADFAIL";

			equal 13853 : return "ERROR_IPSEC_IKE_FAILSSPINIT";

			equal 13854 : return "ERROR_IPSEC_IKE_FAILQUERYSSP";

			equal 13855 : return "ERROR_IPSEC_IKE_SRVACQFAIL";

			equal 13856 : return "ERROR_IPSEC_IKE_SRVQUERYCRED";

			equal 13857 : return "ERROR_IPSEC_IKE_GETSPIFAIL";

			equal 13858 : return "ERROR_IPSEC_IKE_INVALID_FILTER";

			equal 13859 : return "ERROR_IPSEC_IKE_OUT_OF_MEMORY";

			equal 13860 : return "ERROR_IPSEC_IKE_ADD_UPDATE_KEY_FAILED";

			equal 13861 : return "ERROR_IPSEC_IKE_INVALID_POLICY";

			equal 13862 : return "ERROR_IPSEC_IKE_UNKNOWN_DOI";

			equal 13863 : return "ERROR_IPSEC_IKE_INVALID_SITUATION";

			equal 13864 : return "ERROR_IPSEC_IKE_DH_FAILURE";

			equal 13865 : return "ERROR_IPSEC_IKE_INVALID_GROUP";

			equal 13866 : return "ERROR_IPSEC_IKE_ENCRYPT";

			equal 13867 : return "ERROR_IPSEC_IKE_DECRYPT";

			equal 13868 : return "ERROR_IPSEC_IKE_POLICY_MATCH";

			equal 13869 : return "ERROR_IPSEC_IKE_UNSUPPORTED_ID";

			equal 13870 : return "ERROR_IPSEC_IKE_INVALID_HASH";

			equal 13871 : return "ERROR_IPSEC_IKE_INVALID_HASH_ALG";

			equal 13872 : return "ERROR_IPSEC_IKE_INVALID_HASH_SIZE";

			equal 13873 : return "ERROR_IPSEC_IKE_INVALID_ENCRYPT_ALG";

			equal 13874 : return "ERROR_IPSEC_IKE_INVALID_AUTH_ALG";

			equal 13875 : return "ERROR_IPSEC_IKE_INVALID_SIG";

			equal 13876 : return "ERROR_IPSEC_IKE_LOAD_FAILED";

			equal 13877 : return "ERROR_IPSEC_IKE_RPC_DELETE";

			equal 13878 : return "ERROR_IPSEC_IKE_BENIGN_REINIT";

			equal 13879 : return "ERROR_IPSEC_IKE_INVALID_RESPONDER_LIFETIME_NOTIFY";

			equal 13880 : return "ERROR_IPSEC_IKE_INVALID_MAJOR_VERSION";

			equal 13881 : return "ERROR_IPSEC_IKE_INVALID_CERT_KEYLEN";

			equal 13882 : return "ERROR_IPSEC_IKE_MM_LIMIT";

			equal 13883 : return "ERROR_IPSEC_IKE_NEGOTIATION_DISABLED";

			equal 13884 : return "ERROR_IPSEC_IKE_QM_LIMIT";

			equal 13885 : return "ERROR_IPSEC_IKE_MM_EXPIRED";

			equal 13886 : return "ERROR_IPSEC_IKE_PEER_MM_ASSUMED_INVALID";

			equal 13887 : return "ERROR_IPSEC_IKE_CERT_CHAIN_POLICY_MISMATCH";

			equal 13888 : return "ERROR_IPSEC_IKE_UNEXPECTED_MESSAGE_ID";

			equal 13889 : return "ERROR_IPSEC_IKE_INVALID_AUTH_PAYLOAD";

			equal 13890 : return "ERROR_IPSEC_IKE_DOS_COOKIE_SENT";

			equal 13891 : return "ERROR_IPSEC_IKE_SHUTTING_DOWN";

			equal 13892 : return "ERROR_IPSEC_IKE_CGA_AUTH_FAILED";

			equal 13893 : return "ERROR_IPSEC_IKE_PROCESS_ERR_NATOA";

			equal 13894 : return "ERROR_IPSEC_IKE_INVALID_MM_FOR_QM";

			equal 13895 : return "ERROR_IPSEC_IKE_QM_EXPIRED";

			equal 13896 : return "ERROR_IPSEC_IKE_TOO_MANY_FILTERS";

			equal 13897 : return "ERROR_IPSEC_IKE_NEG_STATUS_END";

			equal 13898 : return "ERROR_IPSEC_IKE_KILL_DUMMY_NAP_TUNNEL";

			equal 13899 : return "ERROR_IPSEC_IKE_INNER_IP_ASSIGNMENT_FAILURE";

			equal 13900 : return "ERROR_IPSEC_IKE_REQUIRE_CP_PAYLOAD_MISSING";

			equal 13901 : return "ERROR_IPSEC_KEY_MODULE_IMPERSONATION_NEGOTIATION_PENDING";

			equal 13902 : return "ERROR_IPSEC_IKE_COEXISTENCE_SUPPRESS";

			equal 13903 : return "ERROR_IPSEC_IKE_RATELIMIT_DROP";

			equal 13904 : return "ERROR_IPSEC_IKE_PEER_DOESNT_SUPPORT_MOBIKE";

			equal 13905 : return "ERROR_IPSEC_IKE_AUTHORIZATION_FAILURE";

			equal 13906 : return "ERROR_IPSEC_IKE_STRONG_CRED_AUTHORIZATION_FAILURE";

			equal 13907 : return "ERROR_IPSEC_IKE_AUTHORIZATION_FAILURE_WITH_OPTIONAL_RETRY";

			equal 13908 : return "ERROR_IPSEC_IKE_STRONG_CRED_AUTHORIZATION_AND_CERTMAP_FAILURE";

			equal 13909 : return "ERROR_IPSEC_IKE_NEG_STATUS_EXTENDED_END";

			equal 13910 : return "ERROR_IPSEC_BAD_SPI";

			equal 13911 : return "ERROR_IPSEC_SA_LIFETIME_EXPIRED";

			equal 13912 : return "ERROR_IPSEC_WRONG_SA";

			equal 13913 : return "ERROR_IPSEC_REPLAY_CHECK_FAILED";

			equal 13914 : return "ERROR_IPSEC_INVALID_PACKET";

			equal 13915 : return "ERROR_IPSEC_INTEGRITY_CHECK_FAILED";

			equal 13916 : return "ERROR_IPSEC_CLEAR_TEXT_DROP";

			equal 13917 : return "ERROR_IPSEC_AUTH_FIREWALL_DROP";

			equal 13918 : return "ERROR_IPSEC_THROTTLE_DROP";

			equal 13925 : return "ERROR_IPSEC_DOSP_BLOCK";

			equal 13926 : return "ERROR_IPSEC_DOSP_RECEIVED_MULTICAST";

			equal 13927 : return "ERROR_IPSEC_DOSP_INVALID_PACKET";

			equal 13928 : return "ERROR_IPSEC_DOSP_STATE_LOOKUP_FAILED";

			equal 13929 : return "ERROR_IPSEC_DOSP_MAX_ENTRIES";

			equal 13930 : return "ERROR_IPSEC_DOSP_KEYMOD_NOT_ALLOWED";

			equal 13931 : return "ERROR_IPSEC_DOSP_NOT_INSTALLED";

			equal 13932 : return "ERROR_IPSEC_DOSP_MAX_PER_IP_RATELIMIT_QUEUES";

			equal 14000 : return "ERROR_SXS_SECTION_NOT_FOUND";

			equal 14001 : return "ERROR_SXS_CANT_GEN_ACTCTX";

			equal 14002 : return "ERROR_SXS_INVALID_ACTCTXDATA_FORMAT";

			equal 14003 : return "ERROR_SXS_ASSEMBLY_NOT_FOUND";

			equal 14004 : return "ERROR_SXS_MANIFEST_FORMAT_ERROR";

			equal 14005 : return "ERROR_SXS_MANIFEST_PARSE_ERROR";

			equal 14006 : return "ERROR_SXS_ACTIVATION_CONTEXT_DISABLED";

			equal 14007 : return "ERROR_SXS_KEY_NOT_FOUND";

			equal 14008 : return "ERROR_SXS_VERSION_CONFLICT";

			equal 14009 : return "ERROR_SXS_WRONG_SECTION_TYPE";

			equal 14010 : return "ERROR_SXS_THREAD_QUERIES_DISABLED";

			equal 14011 : return "ERROR_SXS_PROCESS_DEFAULT_ALREADY_SET";

			equal 14012 : return "ERROR_SXS_UNKNOWN_ENCODING_GROUP";

			equal 14013 : return "ERROR_SXS_UNKNOWN_ENCODING";

			equal 14014 : return "ERROR_SXS_INVALID_XML_NAMESPACE_URI";

			equal 14015 : return "ERROR_SXS_ROOT_MANIFEST_DEPENDENCY_NOT_INSTALLED";

			equal 14016 : return "ERROR_SXS_LEAF_MANIFEST_DEPENDENCY_NOT_INSTALLED";

			equal 14017 : return "ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE";

			equal 14018 : return "ERROR_SXS_MANIFEST_MISSING_REQUIRED_DEFAULT_NAMESPACE";

			equal 14019 : return "ERROR_SXS_MANIFEST_INVALID_REQUIRED_DEFAULT_NAMESPACE";

			equal 14020 : return "ERROR_SXS_PRIVATE_MANIFEST_CROSS_PATH_WITH_REPARSE_POINT";

			equal 14021 : return "ERROR_SXS_DUPLICATE_DLL_NAME";

			equal 14022 : return "ERROR_SXS_DUPLICATE_WINDOWCLASS_NAME";

			equal 14023 : return "ERROR_SXS_DUPLICATE_CLSID";

			equal 14024 : return "ERROR_SXS_DUPLICATE_IID";

			equal 14025 : return "ERROR_SXS_DUPLICATE_TLBID";

			equal 14026 : return "ERROR_SXS_DUPLICATE_PROGID";

			equal 14027 : return "ERROR_SXS_DUPLICATE_ASSEMBLY_NAME";

			equal 14028 : return "ERROR_SXS_FILE_HASH_MISMATCH";

			equal 14029 : return "ERROR_SXS_POLICY_PARSE_ERROR";

			equal 14030 : return "ERROR_SXS_XML_E_MISSINGQUOTE";

			equal 14031 : return "ERROR_SXS_XML_E_COMMENTSYNTAX";

			equal 14032 : return "ERROR_SXS_XML_E_BADSTARTNAMECHAR";

			equal 14033 : return "ERROR_SXS_XML_E_BADNAMECHAR";

			equal 14034 : return "ERROR_SXS_XML_E_BADCHARINSTRING";

			equal 14035 : return "ERROR_SXS_XML_E_XMLDECLSYNTAX";

			equal 14036 : return "ERROR_SXS_XML_E_BADCHARDATA";

			equal 14037 : return "ERROR_SXS_XML_E_MISSINGWHITESPACE";

			equal 14038 : return "ERROR_SXS_XML_E_EXPECTINGTAGEND";

			equal 14039 : return "ERROR_SXS_XML_E_MISSINGSEMICOLON";

			equal 14040 : return "ERROR_SXS_XML_E_UNBALANCEDPAREN";

			equal 14041 : return "ERROR_SXS_XML_E_INTERNALERROR";

			equal 14042 : return "ERROR_SXS_XML_E_UNEXPECTED_WHITESPACE";

			equal 14043 : return "ERROR_SXS_XML_E_INCOMPLETE_ENCODING";

			equal 14044 : return "ERROR_SXS_XML_E_MISSING_PAREN";

			equal 14045 : return "ERROR_SXS_XML_E_EXPECTINGCLOSEQUOTE";

			equal 14046 : return "ERROR_SXS_XML_E_MULTIPLE_COLONS";

			equal 14047 : return "ERROR_SXS_XML_E_INVALID_DECIMAL";

			equal 14048 : return "ERROR_SXS_XML_E_INVALID_HEXIDECIMAL";

			equal 14049 : return "ERROR_SXS_XML_E_INVALID_UNICODE";

			equal 14050 : return "ERROR_SXS_XML_E_WHITESPACEORQUESTIONMARK";

			equal 14051 : return "ERROR_SXS_XML_E_UNEXPECTEDENDTAG";

			equal 14052 : return "ERROR_SXS_XML_E_UNCLOSEDTAG";

			equal 14053 : return "ERROR_SXS_XML_E_DUPLICATEATTRIBUTE";

			equal 14054 : return "ERROR_SXS_XML_E_MULTIPLEROOTS";

			equal 14055 : return "ERROR_SXS_XML_E_INVALIDATROOTLEVEL";

			equal 14056 : return "ERROR_SXS_XML_E_BADXMLDECL";

			equal 14057 : return "ERROR_SXS_XML_E_MISSINGROOT";

			equal 14058 : return "ERROR_SXS_XML_E_UNEXPECTEDEOF";

			equal 14059 : return "ERROR_SXS_XML_E_BADPEREFINSUBSET";

			equal 14060 : return "ERROR_SXS_XML_E_UNCLOSEDSTARTTAG";

			equal 14061 : return "ERROR_SXS_XML_E_UNCLOSEDENDTAG";

			equal 14062 : return "ERROR_SXS_XML_E_UNCLOSEDSTRING";

			equal 14063 : return "ERROR_SXS_XML_E_UNCLOSEDCOMMENT";

			equal 14064 : return "ERROR_SXS_XML_E_UNCLOSEDDECL";

			equal 14065 : return "ERROR_SXS_XML_E_UNCLOSEDCDATA";

			equal 14066 : return "ERROR_SXS_XML_E_RESERVEDNAMESPACE";

			equal 14067 : return "ERROR_SXS_XML_E_INVALIDENCODING";

			equal 14068 : return "ERROR_SXS_XML_E_INVALIDSWITCH";

			equal 14069 : return "ERROR_SXS_XML_E_BADXMLCASE";

			equal 14070 : return "ERROR_SXS_XML_E_INVALID_STANDALONE";

			equal 14071 : return "ERROR_SXS_XML_E_UNEXPECTED_STANDALONE";

			equal 14072 : return "ERROR_SXS_XML_E_INVALID_VERSION";

			equal 14073 : return "ERROR_SXS_XML_E_MISSINGEQUALS";

			equal 14074 : return "ERROR_SXS_PROTECTION_RECOVERY_FAILED";

			equal 14075 : return "ERROR_SXS_PROTECTION_PUBLIC_KEY_TOO_SHORT";

			equal 14076 : return "ERROR_SXS_PROTECTION_CATALOG_NOT_VALID";

			equal 14077 : return "ERROR_SXS_UNTRANSLATABLE_HRESULT";

			equal 14078 : return "ERROR_SXS_PROTECTION_CATALOG_FILE_MISSING";

			equal 14079 : return "ERROR_SXS_MISSING_ASSEMBLY_IDENTITY_ATTRIBUTE";

			equal 14080 : return "ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE_NAME";

			equal 14081 : return "ERROR_SXS_ASSEMBLY_MISSING";

			equal 14082 : return "ERROR_SXS_CORRUPT_ACTIVATION_STACK";

			equal 14083 : return "ERROR_SXS_CORRUPTION";

			equal 14084 : return "ERROR_SXS_EARLY_DEACTIVATION";

			equal 14085 : return "ERROR_SXS_INVALID_DEACTIVATION";

			equal 14086 : return "ERROR_SXS_MULTIPLE_DEACTIVATION";

			equal 14087 : return "ERROR_SXS_PROCESS_TERMINATION_REQUESTED";

			equal 14088 : return "ERROR_SXS_RELEASE_ACTIVATION_CONTEXT";

			equal 14089 : return "ERROR_SXS_SYSTEM_DEFAULT_ACTIVATION_CONTEXT_EMPTY";

			equal 14090 : return "ERROR_SXS_INVALID_IDENTITY_ATTRIBUTE_VALUE";

			equal 14091 : return "ERROR_SXS_INVALID_IDENTITY_ATTRIBUTE_NAME";

			equal 14092 : return "ERROR_SXS_IDENTITY_DUPLICATE_ATTRIBUTE";

			equal 14093 : return "ERROR_SXS_IDENTITY_PARSE_ERROR";

			equal 14094 : return "ERROR_MALFORMED_SUBSTITUTION_STRING";

			equal 14095 : return "ERROR_SXS_INCORRECT_PUBLIC_KEY_TOKEN";

			equal 14096 : return "ERROR_UNMAPPED_SUBSTITUTION_STRING";

			equal 14097 : return "ERROR_SXS_ASSEMBLY_NOT_LOCKED";

			equal 14098 : return "ERROR_SXS_COMPONENT_STORE_CORRUPT";

			equal 14099 : return "ERROR_ADVANCED_INSTALLER_FAILED";

			equal 14100 : return "ERROR_XML_ENCODING_MISMATCH";

			equal 14101 : return "ERROR_SXS_MANIFEST_IDENTITY_SAME_BUT_CONTENTS_DIFFERENT";

			equal 14102 : return "ERROR_SXS_IDENTITIES_DIFFERENT";

			equal 14103 : return "ERROR_SXS_ASSEMBLY_IS_NOT_A_DEPLOYMENT";

			equal 14104 : return "ERROR_SXS_FILE_NOT_PART_OF_ASSEMBLY";

			equal 14105 : return "ERROR_SXS_MANIFEST_TOO_BIG";

			equal 14106 : return "ERROR_SXS_SETTING_NOT_REGISTERED";

			equal 14107 : return "ERROR_SXS_TRANSACTION_CLOSURE_INCOMPLETE";

			equal 14108 : return "ERROR_SMI_PRIMITIVE_INSTALLER_FAILED";

			equal 14109 : return "ERROR_GENERIC_COMMAND_FAILED";

			equal 14110 : return "ERROR_SXS_FILE_HASH_MISSING";

			equal 15000 : return "ERROR_EVT_INVALID_CHANNEL_PATH";

			equal 15001 : return "ERROR_EVT_INVALID_QUERY";

			equal 15002 : return "ERROR_EVT_PUBLISHER_METADATA_NOT_FOUND";

			equal 15003 : return "ERROR_EVT_EVENT_TEMPLATE_NOT_FOUND";

			equal 15004 : return "ERROR_EVT_INVALID_PUBLISHER_NAME";

			equal 15005 : return "ERROR_EVT_INVALID_EVENT_DATA";

			equal 15007 : return "ERROR_EVT_CHANNEL_NOT_FOUND";

			equal 15008 : return "ERROR_EVT_MALFORMED_XML_TEXT";

			equal 15009 : return "ERROR_EVT_SUBSCRIPTION_TO_DIRECT_CHANNEL";

			equal 15010 : return "ERROR_EVT_CONFIGURATION_ERROR";

			equal 15011 : return "ERROR_EVT_QUERY_RESULT_STALE";

			equal 15012 : return "ERROR_EVT_QUERY_RESULT_INVALID_POSITION";

			equal 15013 : return "ERROR_EVT_NON_VALIDATING_MSXML";

			equal 15014 : return "ERROR_EVT_FILTER_ALREADYSCOPED";

			equal 15015 : return "ERROR_EVT_FILTER_NOTELTSET";

			equal 15016 : return "ERROR_EVT_FILTER_INVARG";

			equal 15017 : return "ERROR_EVT_FILTER_INVTEST";

			equal 15018 : return "ERROR_EVT_FILTER_INVTYPE";

			equal 15019 : return "ERROR_EVT_FILTER_PARSEERR";

			equal 15020 : return "ERROR_EVT_FILTER_UNSUPPORTEDOP";

			equal 15021 : return "ERROR_EVT_FILTER_UNEXPECTEDTOKEN";

			equal 15022 : return "ERROR_EVT_INVALID_OPERATION_OVER_ENABLED_DIRECT_CHANNEL";

			equal 15023 : return "ERROR_EVT_INVALID_CHANNEL_PROPERTY_VALUE";

			equal 15024 : return "ERROR_EVT_INVALID_PUBLISHER_PROPERTY_VALUE";

			equal 15025 : return "ERROR_EVT_CHANNEL_CANNOT_ACTIVATE";

			equal 15026 : return "ERROR_EVT_FILTER_TOO_COMPLEX";

			equal 15027 : return "ERROR_EVT_MESSAGE_NOT_FOUND";

			equal 15028 : return "ERROR_EVT_MESSAGE_ID_NOT_FOUND";

			equal 15029 : return "ERROR_EVT_UNRESOLVED_VALUE_INSERT";

			equal 15030 : return "ERROR_EVT_UNRESOLVED_PARAMETER_INSERT";

			equal 15031 : return "ERROR_EVT_MAX_INSERTS_REACHED";

			equal 15032 : return "ERROR_EVT_EVENT_DEFINITION_NOT_FOUND";

			equal 15033 : return "ERROR_EVT_MESSAGE_LOCALE_NOT_FOUND";

			equal 15034 : return "ERROR_EVT_VERSION_TOO_OLD";

			equal 15035 : return "ERROR_EVT_VERSION_TOO_NEW";

			equal 15036 : return "ERROR_EVT_CANNOT_OPEN_CHANNEL_OF_QUERY";

			equal 15037 : return "ERROR_EVT_PUBLISHER_DISABLED";

			equal 15038 : return "ERROR_EVT_FILTER_OUT_OF_RANGE";

			equal 15080 : return "ERROR_EC_SUBSCRIPTION_CANNOT_ACTIVATE";

			equal 15081 : return "ERROR_EC_LOG_DISABLED";

			equal 15082 : return "ERROR_EC_CIRCULAR_FORWARDING";

			equal 15083 : return "ERROR_EC_CREDSTORE_FULL";

			equal 15084 : return "ERROR_EC_CRED_NOT_FOUND";

			equal 15085 : return "ERROR_EC_NO_ACTIVE_CHANNEL";

			equal 15100 : return "ERROR_MUI_FILE_NOT_FOUND";

			equal 15101 : return "ERROR_MUI_INVALID_FILE";

			equal 15102 : return "ERROR_MUI_INVALID_RC_CONFIG";

			equal 15103 : return "ERROR_MUI_INVALID_LOCALE_NAME";

			equal 15104 : return "ERROR_MUI_INVALID_ULTIMATEFALLBACK_NAME";

			equal 15105 : return "ERROR_MUI_FILE_NOT_LOADED";

			equal 15106 : return "ERROR_RESOURCE_ENUM_USER_STOP";

			equal 15107 : return "ERROR_MUI_INTLSETTINGS_UILANG_NOT_INSTALLED";

			equal 15108 : return "ERROR_MUI_INTLSETTINGS_INVALID_LOCALE_NAME";

			equal 15110 : return "ERROR_MRM_RUNTIME_NO_DEFAULT_OR_NEUTRAL_RESOURCE";

			equal 15111 : return "ERROR_MRM_INVALID_PRICONFIG";

			equal 15112 : return "ERROR_MRM_INVALID_FILE_TYPE";

			equal 15113 : return "ERROR_MRM_UNKNOWN_QUALIFIER";

			equal 15114 : return "ERROR_MRM_INVALID_QUALIFIER_VALUE";

			equal 15115 : return "ERROR_MRM_NO_CANDIDATE";

			equal 15116 : return "ERROR_MRM_NO_MATCH_OR_DEFAULT_CANDIDATE";

			equal 15117 : return "ERROR_MRM_RESOURCE_TYPE_MISMATCH";

			equal 15118 : return "ERROR_MRM_DUPLICATE_MAP_NAME";

			equal 15119 : return "ERROR_MRM_DUPLICATE_ENTRY";

			equal 15120 : return "ERROR_MRM_INVALID_RESOURCE_IDENTIFIER";

			equal 15121 : return "ERROR_MRM_FILEPATH_TOO_LONG";

			equal 15122 : return "ERROR_MRM_UNSUPPORTED_DIRECTORY_TYPE";

			equal 15126 : return "ERROR_MRM_INVALID_PRI_FILE";

			equal 15127 : return "ERROR_MRM_NAMED_RESOURCE_NOT_FOUND";

			equal 15135 : return "ERROR_MRM_MAP_NOT_FOUND";

			equal 15136 : return "ERROR_MRM_UNSUPPORTED_PROFILE_TYPE";

			equal 15137 : return "ERROR_MRM_INVALID_QUALIFIER_OPERATOR";

			equal 15138 : return "ERROR_MRM_INDETERMINATE_QUALIFIER_VALUE";

			equal 15139 : return "ERROR_MRM_AUTOMERGE_ENABLED";

			equal 15140 : return "ERROR_MRM_TOO_MANY_RESOURCES";

			equal 15200 : return "ERROR_MCA_INVALID_CAPABILITIES_STRING";

			equal 15201 : return "ERROR_MCA_INVALID_VCP_VERSION";

			equal 15202 : return "ERROR_MCA_MONITOR_VIOLATES_MCCS_SPECIFICATION";

			equal 15203 : return "ERROR_MCA_MCCS_VERSION_MISMATCH";

			equal 15204 : return "ERROR_MCA_UNSUPPORTED_MCCS_VERSION";

			equal 15205 : return "ERROR_MCA_INTERNAL_ERROR";

			equal 15206 : return "ERROR_MCA_INVALID_TECHNOLOGY_TYPE_RETURNED";

			equal 15207 : return "ERROR_MCA_UNSUPPORTED_COLOR_TEMPERATURE";

			equal 15250 : return "ERROR_AMBIGUOUS_SYSTEM_DEVICE";

			equal 15299 : return "ERROR_SYSTEM_DEVICE_NOT_FOUND";

			equal 15300 : return "ERROR_HASH_NOT_SUPPORTED";

			equal 15301 : return "ERROR_HASH_NOT_PRESENT";

			equal 15321 : return "ERROR_SECONDARY_IC_PROVIDER_NOT_REGISTERED";

			equal 15322 : return "ERROR_GPIO_CLIENT_INFORMATION_INVALID";

			equal 15323 : return "ERROR_GPIO_VERSION_NOT_SUPPORTED";

			equal 15324 : return "ERROR_GPIO_INVALID_REGISTRATION_PACKET";

			equal 15325 : return "ERROR_GPIO_OPERATION_DENIED";

			equal 15326 : return "ERROR_GPIO_INCOMPATIBLE_CONNECT_MODE";

			equal 15327 : return "ERROR_GPIO_INTERRUPT_ALREADY_UNMASKED";

			equal 15400 : return "ERROR_CANNOT_SWITCH_RUNLEVEL";

			equal 15401 : return "ERROR_INVALID_RUNLEVEL_SETTING";

			equal 15402 : return "ERROR_RUNLEVEL_SWITCH_TIMEOUT";

			equal 15403 : return "ERROR_RUNLEVEL_SWITCH_AGENT_TIMEOUT";

			equal 15404 : return "ERROR_RUNLEVEL_SWITCH_IN_PROGRESS";

			equal 15405 : return "ERROR_SERVICES_FAILED_AUTOSTART";

			equal 15501 : return "ERROR_COM_TASK_STOP_PENDING";

			equal 15600 : return "ERROR_INSTALL_OPEN_PACKAGE_FAILED";

			equal 15601 : return "ERROR_INSTALL_PACKAGE_NOT_FOUND";

			equal 15602 : return "ERROR_INSTALL_INVALID_PACKAGE";

			equal 15603 : return "ERROR_INSTALL_RESOLVE_DEPENDENCY_FAILED";

			equal 15604 : return "ERROR_INSTALL_OUT_OF_DISK_SPACE";

			equal 15605 : return "ERROR_INSTALL_NETWORK_FAILURE";

			equal 15606 : return "ERROR_INSTALL_REGISTRATION_FAILURE";

			equal 15607 : return "ERROR_INSTALL_DEREGISTRATION_FAILURE";

			equal 15608 : return "ERROR_INSTALL_CANCEL";

			equal 15609 : return "ERROR_INSTALL_FAILED";

			equal 15610 : return "ERROR_REMOVE_FAILED";

			equal 15611 : return "ERROR_PACKAGE_ALREADY_EXISTS";

			equal 15612 : return "ERROR_NEEDS_REMEDIATION";

			equal 15613 : return "ERROR_INSTALL_PREREQUISITE_FAILED";

			equal 15614 : return "ERROR_PACKAGE_REPOSITORY_CORRUPTED";

			equal 15615 : return "ERROR_INSTALL_POLICY_FAILURE";

			equal 15616 : return "ERROR_PACKAGE_UPDATING";

			equal 15617 : return "ERROR_DEPLOYMENT_BLOCKED_BY_POLICY";

			equal 15618 : return "ERROR_PACKAGES_IN_USE";

			equal 15619 : return "ERROR_RECOVERY_FILE_CORRUPT";

			equal 15620 : return "ERROR_INVALID_STAGED_SIGNATURE";

			equal 15621 : return "ERROR_DELETING_EXISTING_APPLICATIONDATA_STORE_FAILED";

			equal 15622 : return "ERROR_INSTALL_PACKAGE_DOWNGRADE";

			equal 15623 : return "ERROR_SYSTEM_NEEDS_REMEDIATION";

			equal 15624 : return "ERROR_APPX_INTEGRITY_FAILURE_CLR_NGEN";

			equal 15625 : return "ERROR_RESILIENCY_FILE_CORRUPT";

			equal 15626 : return "ERROR_INSTALL_FIREWALL_SERVICE_NOT_RUNNING";

			equal 15700 : return "APPMODEL_ERROR_NO_PACKAGE";

			equal 15701 : return "APPMODEL_ERROR_PACKAGE_RUNTIME_CORRUPT";

			equal 15702 : return "APPMODEL_ERROR_PACKAGE_IDENTITY_CORRUPT";

			equal 15703 : return "APPMODEL_ERROR_NO_APPLICATION";

			equal 15800 : return "ERROR_STATE_LOAD_STORE_FAILED";

			equal 15801 : return "ERROR_STATE_GET_VERSION_FAILED";

			equal 15802 : return "ERROR_STATE_SET_VERSION_FAILED";

			equal 15803 : return "ERROR_STATE_STRUCTURED_RESET_FAILED";

			equal 15804 : return "ERROR_STATE_OPEN_CONTAINER_FAILED";

			equal 15805 : return "ERROR_STATE_CREATE_CONTAINER_FAILED";

			equal 15806 : return "ERROR_STATE_DELETE_CONTAINER_FAILED";

			equal 15807 : return "ERROR_STATE_READ_SETTING_FAILED";

			equal 15808 : return "ERROR_STATE_WRITE_SETTING_FAILED";

			equal 15809 : return "ERROR_STATE_DELETE_SETTING_FAILED";

			equal 15810 : return "ERROR_STATE_QUERY_SETTING_FAILED";

			equal 15811 : return "ERROR_STATE_READ_COMPOSITE_SETTING_FAILED";

			equal 15812 : return "ERROR_STATE_WRITE_COMPOSITE_SETTING_FAILED";

			equal 15813 : return "ERROR_STATE_ENUMERATE_CONTAINER_FAILED";

			equal 15814 : return "ERROR_STATE_ENUMERATE_SETTINGS_FAILED";

			equal 15815 : return "ERROR_STATE_COMPOSITE_SETTING_VALUE_SIZE_LIMIT_EXCEEDED";

			equal 15816 : return "ERROR_STATE_SETTING_VALUE_SIZE_LIMIT_EXCEEDED";

			equal 15817 : return "ERROR_STATE_SETTING_NAME_SIZE_LIMIT_EXCEEDED";

			equal 15818 : return "ERROR_STATE_CONTAINER_NAME_SIZE_LIMIT_EXCEEDED";

			equal 15841 : return "ERROR_API_UNAVAILABLE";

			//------------------------------------------------------------------------

			equal 12111 : return "ERROR_FTP_DROPPED";

			equal 12112 : return "ERROR_FTP_NO_PASSIVE_MODE";

			equal 12110 : return "ERROR_FTP_TRANSFER_IN_PROGRESS";

			equal 12137 : return "ERROR_GOPHER_ATTRIBUTE_NOT_FOUND";

			equal 12132 : return "ERROR_GOPHER_DATA_ERROR";

			equal 12133 : return "ERROR_GOPHER_END_OF_DATA";

			equal 12135 : return "ERROR_GOPHER_INCORRECT_LOCATOR_TYPE";

			equal 12134 : return "ERROR_GOPHER_INVALID_LOCATOR";

			equal 12131 : return "ERROR_GOPHER_NOT_FILE";

			equal 12136 : return "ERROR_GOPHER_NOT_GOPHER_PLUS";

			equal 12130 : return "ERROR_GOPHER_PROTOCOL_ERROR";

			equal 12138 : return "ERROR_GOPHER_UNKNOWN_LOCATOR";

			equal 12162 : return "ERROR_HTTP_COOKIE_DECLINED";

			equal 12161 : return "ERROR_HTTP_COOKIE_NEEDS_CONFIRMATION";

			equal 12151 : return "ERROR_HTTP_DOWNLEVEL_SERVER";

			equal 12155 : return "ERROR_HTTP_HEADER_ALREADY_EXISTS";

			equal 12150 : return "ERROR_HTTP_HEADER_NOT_FOUND";

			equal 12153 : return "ERROR_HTTP_INVALID_HEADER";

			equal 12154 : return "ERROR_HTTP_INVALID_QUERY_REQUEST";

			equal 12152 : return "ERROR_HTTP_INVALID_SERVER_RESPONSE";

			equal 12160 : return "ERROR_HTTP_NOT_REDIRECTED";

			equal 12156 : return "ERROR_HTTP_REDIRECT_FAILED";

			equal 12168 : return "ERROR_HTTP_REDIRECT_NEEDS_CONFIRMATION";

			equal 12047 : return "ERROR_INTERNET_ASYNC_THREAD_FAILED";

			equal 12166 : return "ERROR_INTERNET_BAD_AUTO_PROXY_SCRIPT";

			equal 12010 : return "ERROR_INTERNET_BAD_OPTION_LENGTH";

			equal 12022 : return "ERROR_INTERNET_BAD_REGISTRY_PARAMETER";

			equal 12029 : return "ERROR_INTERNET_CANNOT_CONNECT";

			equal 12042 : return "ERROR_INTERNET_CHG_POST_IS_NON_SECURE";

			equal 12044 : return "ERROR_INTERNET_CLIENT_AUTH_CERT_NEEDED";

			equal 12046 : return "ERROR_INTERNET_CLIENT_AUTH_NOT_SETUP";

			equal 12030 : return "ERROR_INTERNET_CONNECTION_ABORTED";

			equal 12031 : return "ERROR_INTERNET_CONNECTION_RESET";

			equal 12175 : return "ERROR_INTERNET_DECODING_FAILED";

			equal 12049 : return "ERROR_INTERNET_DIALOG_PENDING";

			equal 12163 : return "ERROR_INTERNET_DISCONNECTED";

			equal 12003 : return "ERROR_INTERNET_EXTENDED_ERROR";

			equal 12171 : return "ERROR_INTERNET_FAILED_DUETOSECURITYCHECK";

			equal 12032 : return "ERROR_INTERNET_FORCE_RETRY";

			equal 12054 : return "ERROR_INTERNET_FORTEZZA_LOGIN_NEEDED";

			equal 12036 : return "ERROR_INTERNET_HANDLE_EXISTS";

			equal 12039 : return "ERROR_INTERNET_HTTP_TO_HTTPS_ON_REDIR";

			equal 12052 : return "ERROR_INTERNET_HTTPS_HTTP_SUBMIT_REDIR";

			equal 12040 : return "ERROR_INTERNET_HTTPS_TO_HTTP_ON_REDIR";

			equal 12027 : return "ERROR_INTERNET_INCORRECT_FORMAT";

			equal 12019 : return "ERROR_INTERNET_INCORRECT_HANDLE_STATE";

			equal 12018 : return "ERROR_INTERNET_INCORRECT_HANDLE_TYPE";

			equal 12014 : return "ERROR_INTERNET_INCORRECT_PASSWORD";

			equal 12013 : return "ERROR_INTERNET_INCORRECT_USER_NAME";

			equal 12053 : return "ERROR_INTERNET_INSERT_CDROM";

			equal 12004 : return "ERROR_INTERNET_INTERNAL_ERROR";

			equal 12045 : return "ERROR_INTERNET_INVALID_CA";

			equal 12016 : return "ERROR_INTERNET_INVALID_OPERATION";

			equal 12009 : return "ERROR_INTERNET_INVALID_OPTION";

			equal 12033 : return "ERROR_INTERNET_INVALID_PROXY_REQUEST";

			equal 12005 : return "ERROR_INTERNET_INVALID_URL";

			equal 12028 : return "ERROR_INTERNET_ITEM_NOT_FOUND";

			equal 12015 : return "ERROR_INTERNET_LOGIN_FAILURE";

			equal 12174 : return "ERROR_INTERNET_LOGIN_FAILURE_DISPLAY_ENTITY_BODY";

			equal 12041 : return "ERROR_INTERNET_MIXED_SECURITY";

			equal 12007 : return "ERROR_INTERNET_NAME_NOT_RESOLVED";

			equal 12173 : return "ERROR_INTERNET_NEED_MSN_SSPI_PKG";

			equal 12034 : return "ERROR_INTERNET_NEED_UI";

			equal 12025 : return "ERROR_INTERNET_NO_CALLBACK";

			equal 12024 : return "ERROR_INTERNET_NO_CONTEXT";

			equal 12023 : return "ERROR_INTERNET_NO_DIRECT_ACCESS";

			equal 12172 : return "ERROR_INTERNET_NOT_INITIALIZED";

			equal 12020 : return "ERROR_INTERNET_NOT_PROXY_REQUEST";

			equal 12017 : return "ERROR_INTERNET_OPERATION_CANCELLED";

			equal 12011 : return "ERROR_INTERNET_OPTION_NOT_SETTABLE";

			equal 12001 : return "ERROR_INTERNET_OUT_OF_HANDLES";

			equal 12043 : return "ERROR_INTERNET_POST_IS_NON_SECURE";

			equal 12008 : return "ERROR_INTERNET_PROTOCOL_NOT_FOUND";

			equal 12165 : return "ERROR_INTERNET_PROXY_SERVER_UNREACHABLE";

			equal 12048 : return "ERROR_INTERNET_REDIRECT_SCHEME_CHANGE";

			equal 12021 : return "ERROR_INTERNET_REGISTRY_VALUE_NOT_FOUND";

			equal 12026 : return "ERROR_INTERNET_REQUEST_PENDING";

			equal 12050 : return "ERROR_INTERNET_RETRY_DIALOG";

			equal 12038 : return "ERROR_INTERNET_SEC_CERT_CN_INVALID";

			equal 12037 : return "ERROR_INTERNET_SEC_CERT_DATE_INVALID";

			equal 12055 : return "ERROR_INTERNET_SEC_CERT_ERRORS";

			equal 12056 : return "ERROR_INTERNET_SEC_CERT_NO_REV";

			equal 12057 : return "ERROR_INTERNET_SEC_CERT_REV_FAILED";

			equal 12170 : return "ERROR_INTERNET_SEC_CERT_REVOKED";

			equal 12169 : return "ERROR_INTERNET_SEC_INVALID_CERT";

			equal 12157 : return "ERROR_INTERNET_SECURITY_CHANNEL_ERROR";

			equal 12164 : return "ERROR_INTERNET_SERVER_UNREACHABLE";

			equal 12012 : return "ERROR_INTERNET_SHUTDOWN";

			equal 12159 : return "ERROR_INTERNET_TCPIP_NOT_INSTALLED";

			equal 12002 : return "ERROR_INTERNET_TIMEOUT";

			equal 12158 : return "ERROR_INTERNET_UNABLE_TO_CACHE_FILE";

			equal 12167 : return "ERROR_INTERNET_UNABLE_TO_DOWNLOAD_SCRIPT";

			equal 12006 : return "ERROR_INTERNET_UNRECOGNIZED_SCHEME";

			//------------------------------------------------------------------------

			equal 12178 : return "ERROR_WINHTTP_AUTO_PROXY_SERVICE_ERROR";

			equal 12180 : return "ERROR_WINHTTP_AUTODETECTION_FAILED";

			equal 12103 : return "ERROR_WINHTTP_CANNOT_CALL_AFTER_OPEN";

			equal 12102 : return "ERROR_WINHTTP_CANNOT_CALL_AFTER_SEND";

			equal 12100 : return "ERROR_WINHTTP_CANNOT_CALL_BEFORE_OPEN";

			equal 12101 : return "ERROR_WINHTTP_CANNOT_CALL_BEFORE_SEND";

			equal 12183 : return "ERROR_WINHTTP_CHUNKED_ENCODING_HEADER_SIZE_OVERFLOW";

			equal 12181 : return "ERROR_WINHTTP_HEADER_COUNT_EXCEEDED";

			equal 12182 : return "ERROR_WINHTTP_HEADER_SIZE_OVERFLOW";

			equal 12184 : return "ERROR_WINHTTP_RESPONSE_DRAIN_OVERFLOW";

			equal 12177 : return "ERROR_WINHTTP_SCRIPT_EXECUTION_ERROR";

			equal 12179 : return "ERROR_WINHTTP_SECURE_CERT_WRONG_USAGE";

			equal 12176 : return "ERROR_WINHTTP_UNHANDLED_SCRIPT_TYPE";

			//------------------------------------------------------------------------

			other : return null;
		}
	}




	static
	proc
	Запись_Мнемоника_Ошибки(readonly uint32 Код_Ошибки)
	{
		try
		{
			readonly
			ascii8 *
			readonly
			Мнемоника =
			Мнемоника_Ошибки(Код_Ошибки);




			if (Мнемоника != null)
			{
				Запись(L"Мнемоника ошибки = ", Мнемоника);
			}
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_GetLastError(readonly uint32 GetLastError)
	{
		try
		{
			Запись(L"GetLastError() = ", GetLastError);

			Запись_Мнемоника_Ошибки(GetLastError);

			Запись_Описание_Ошибки(GetLastError);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_GetLastError()
	{
		try
		{
			readonly
			uint32
			Последняя_Ошибка =
			Framework::GetLastError();




			Запись_GetLastError(Последняя_Ошибка);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Код_И_Описание_Ошибки(readonly uint32 Код_Ошибки)
	{
		try
		{
			Запись(L"Код ошибки = ", Код_Ошибки);

			Запись_Мнемоника_Ошибки(Код_Ошибки);

			Запись_Описание_Ошибки(Код_Ошибки);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_WSAGetLastError(readonly int32 WSAGetLastError)
	{
		try
		{
			Запись(L"WSAGetLastError() = ", WSAGetLastError);

			Запись_Мнемоника_Ошибки(WSAGetLastError);

			Запись_Описание_Ошибки(WSAGetLastError);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_WSAGetLastError()
	{
		try
		{
			readonly
			int32
			WSAGetLastError =
			Framework::WSAGetLastError();




			Запись_WSAGetLastError(WSAGetLastError);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	/// <summary>
	/// Ошибки общего диалога
	/// </summary>
	namespace Ошибки_Общего_Диалога
	{
		static
		readonly
		ascii8 *
		Имена_0001_000C[] =
		{
			"CDERR_STRUCTSIZE",			// 0x0001
			"CDERR_INITIALIZATION",		// 0x0002
			"CDERR_NOTEMPLATE",			// 0x0003
			"CDERR_NOHINSTANCE",		// 0x0004
			"CDERR_LOADSTRFAILURE",		// 0x0005
			"CDERR_FINDRESFAILURE",		// 0x0006
			"CDERR_LOADRESFAILURE",		// 0x0007
			"CDERR_LOCKRESFAILURE",		// 0x0008
			"CDERR_MEMALLOCFAILURE",	// 0x0009
			"CDERR_MEMLOCKFAILURE",		// 0x000A
			"CDERR_NOHOOK",				// 0x000B
			"CDERR_REGISTERMSGFAIL"		// 0x000C
		};




		static
		readonly
		ascii8 *
		Сообщения_0001_000C[] =
		{
			// 0x0001
			"The lStructSize member of the initialization structure for the corresponding common dialog box is invalid.",
			// 0x0002
			"The common dialog box function failed during initialization. This error often occurs when sufficient memory is not available.",
			// 0x0003
			"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding template.",
			// 0x0004
			"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding instance handle.",
			// 0x0005
			"The common dialog box function failed to load a specified string.",
			// 0x0006
			"The common dialog box function failed to find a specified resource.",
			// 0x0007
			"The common dialog box function failed to load a specified resource.",
			// 0x0008
			"The common dialog box function failed to lock a specified resource.",
			// 0x0009
			"The common dialog box function was unable to allocate memory for internal structures.",
			// 0x000A
			"The common dialog box function was unable to lock the memory associated with a handle.",
			// 0x000B
			"The ENABLEHOOK flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a pointer to a corresponding hook procedure.",
			// 0x000C
			"The RegisterWindowMessage function returned an error code when it was called by the common dialog box function."
		};




		static
		readonly
		ascii8 *
		Имена_1001_100C[] =
		{
			"PDERR_SETUPFAILURE",		// 0x1001
			"PDERR_PARSEFAILURE",		// 0x1002
			"PDERR_RETDEFFAILURE",		// 0x1003
			"PDERR_LOADDRVFAILURE",		// 0x1004
			"PDERR_GETDEVMODEFAIL",		// 0x1005
			"PDERR_INITFAILURE",		// 0x1006
			"PDERR_NODEVICES",			// 0x1007
			"PDERR_NODEFAULTPRN",		// 0x1008
			"PDERR_DNDMMISMATCH",		// 0x1009
			"PDERR_CREATEICFAILURE",	// 0x100A
			"PDERR_PRINTERNOTFOUND",	// 0x100B
			"PDERR_DEFAULTDIFFERENT"	// 0x100C
		};




		static
		readonly
		ascii8 *
		Сообщения_1001_100C[] =
		{
			// 0x1001
			"The PrintDlg function failed to load the required resources.",
			// 0x1002
			"The PrintDlg function failed to parse the strings in the [devices] section of the WIN.INI file.",
			// 0x1003
			"The PD_RETURNDEFAULT flag was specified in the Flags member of the PRINTDLG structure, but the hDevMode or hDevNames member was not NULL.",
			// 0x1004
			"The PrintDlg function failed to load the device driver for the specified printer.",
			// 0x1005
			"The printer driver failed to initialize a DEVMODE structure.",
			// 0x1006
			"The PrintDlg function failed during initialization, and there is no more specific extended error code to describe the failure. This is the generic default error code for the function.",
			// 0x1007
			"No printer drivers were found.",
			// 0x1008
			"A default printer does not exist.",
			// 0x1009
			"The data in the DEVMODE and DEVNAMES structures describes two different printers.",
			// 0x100A
			"The PrintDlg function failed when it attempted to create an information context.",
			// 0x100B
			"The [devices] section of the WIN.INI file did not contain an entry for the requested printer.",
			// 0x100C
			"You called the PrintDlg function with the DN_DEFAULTPRN flag specified in the wDefault member of the DEVNAMES structure, but the printer described by the other structure members did not match the current default printer. This error occurs when you store the DEVNAMES structure, and the user changes the default printer by using the Control Panel.	To use the printer described by the DEVNAMES structure, clear the DN_DEFAULTPRN flag and call PrintDlg again. To use the default printer, replace the DEVNAMES structure(and the structure, if one exists) with NULL; and call PrintDlg again."
		};




		static
		readonly
		ascii8 *
		Имена_2001_2002[] =
		{
			"CFERR_NOFONTS",			// 0x2001
			"CFERR_MAXLESSTHANMIN"		// 0x2002
		};




		static
		readonly
		ascii8 *
		Сообщения_2001_2002[] =
		{
			// 0x2001
			"No fonts exist.",
			// 0x2002
			"The size specified in the nSizeMax member of the CHOOSEFONT structure is less than the size specified in the nSizeMin member."
		};




		static
		readonly
		ascii8 *
		Имена_3001_3003[] =
		{
			"FNERR_SUBCLASSFAILURE",	// 0x3001
			"FNERR_INVALIDFILENAME",	// 0x3002
			"FNERR_BUFFERTOOSMALL"		// 0x3003
		};




		static
		readonly
		ascii8 *
		Сообщения_3001_3003[] =
		{
			// 0x3001
			"An attempt to subclass a list box failed because sufficient memory was not available.",
			// 0x3002
			"A file name is invalid.",
			// 0x3003
			"The buffer pointed to by the lpstrFile member of the OPENFILENAME structure is too small for the file name specified by the user. The first two bytes of the lpstrFile buffer contain an integer value specifying the size required to receive the full name, in characters."
		};




		static
		readonly
		ascii8 *
		Имя_4001 = "FRERR_BUFFERLENGTHZERO";




		static
		readonly
		ascii8 *
		Сообщение_4001 = "A member of the FINDREPLACE structure points to an invalid buffer.";




		static
		readonly
		ascii8 *
		Имя_FFFF = "CDERR_DIALOGFAILURE";




		static
		readonly
		ascii8 *
		Сообщение_FFFF = "The dialog box could not be created. The common dialog box function's call to the DialogBox function failed. For example, this error occurs if the common dialog box call specifies an invalid window handle.";
	}




	proc
	Запись_CommDlgExtendedError()
	{
		try
		{
			readonly
			uint32
			Код_Ошибки =
			Framework::CommDlgExtendedError();




			Запись(L"CommDlgExtendedError() = ", Код_Ошибки);




			readonly
			ascii8 *
			Имя = null;

			if (Код_Ошибки >= 0x0001 && Код_Ошибки <= 0x000C)
			{
				Имя = Ошибки_Общего_Диалога::Имена_0001_000C[Код_Ошибки - 0x0001];
			}
			else if (Код_Ошибки >= 0x1001 && Код_Ошибки <= 0x100C)
			{
				Имя = Ошибки_Общего_Диалога::Имена_1001_100C[Код_Ошибки - 0x1001];
			}
			else if (Код_Ошибки >= 0x2001 && Код_Ошибки <= 0x2002)
			{
				Имя = Ошибки_Общего_Диалога::Имена_2001_2002[Код_Ошибки - 0x2001];
			}
			else if (Код_Ошибки >= 0x3001 && Код_Ошибки <= 0x3003)
			{
				Имя = Ошибки_Общего_Диалога::Имена_3001_3003[Код_Ошибки - 0x3001];
			}
			else if (Код_Ошибки == 0x4001)
			{
				Имя = Ошибки_Общего_Диалога::Имя_4001;
			}
			else if (Код_Ошибки == 0xFFFF)
			{
				Имя = Ошибки_Общего_Диалога::Имя_FFFF;
			}




			if (Имя != null)
			{
				Запись(L"Имя ошибки общего диалога = ", Имя);
			}




			readonly ascii8 * Сообщение = null;

			if (Код_Ошибки >= 0x0001 && Код_Ошибки <= 0x000C)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_0001_000C[Код_Ошибки - 0x0001];
			}
			else if (Код_Ошибки >= 0x1001 && Код_Ошибки <= 0x100C)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_1001_100C[Код_Ошибки - 0x1001];
			}
			else if (Код_Ошибки >= 0x2001 && Код_Ошибки <= 0x2002)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_2001_2002[Код_Ошибки - 0x2001];
			}
			else if (Код_Ошибки >= 0x3001 && Код_Ошибки <= 0x3003)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщения_3001_3003[Код_Ошибки - 0x3001];
			}
			else if (Код_Ошибки == 0x4001)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщение_4001;
			}
			else if (Код_Ошибки == 0xFFFF)
			{
				Сообщение = Ошибки_Общего_Диалога::Сообщение_FFFF;
			}




			if (Сообщение != null)
			{
				Запись(L"Сообщение ошибки общего диалога = ", Сообщение);
			}
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}
}
