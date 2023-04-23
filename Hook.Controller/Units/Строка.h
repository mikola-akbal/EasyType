#pragma once




#include "Исключение.h"
#include "Generic.h"




/// <summary>
/// Строка
/// </summary>
namespace Строка
{
	/// <summary>
	/// Кодировка строки
	/// </summary>
	namespace Кодировка
	{
		/// <summary>
		/// Кодировка Sueuf - Simple Unique Extensible Unicode Format
		/// </summary>
		readonly uint8 Sueuf = 0;




		/// <summary>
		/// Кодировка UTF-16 LE
		/// </summary>
		/// 
		/// <remarks>
		/// Microsoft C/C++ wchar_t
		/// </remarks>
		readonly uint8 Uni_16_Le = 1;




		/// <summary>
		/// Кодировка ASCII8
		/// </summary>
		/// 
		/// <remarks>
		/// 8 бит - 1 байт.
		/// 
		/// Численное значение байта является кодом Unicode.
		/// 
		/// Отличается от Microsoft C/C++ char тем, что не может содержать расширенные символы ASCII,
		/// принадлежащие множеству кодовых таблиц.
		/// 
		/// Отличие от char в том, что кодировка ASCII8 имеет полную определённость.
		/// </remarks>
		readonly uint8 Ascii_8 = 2;




		/// <summary>
		/// Кодировка UTF-8
		/// </summary>
		readonly uint8 Uni_8 = 3;
	};




	/// <summary>
	/// Исключение строки
	/// </summary>
	class Исключение_Строки : public Исключение
	{
		public: Исключение_Строки() : Исключение()
		{
			Имя_Типа = L"Исключение_Строки";
		}
	};




	/// <summary>
	/// Преобразование строки
	/// </summary>
	namespace Преобразование
	{
		/// <summary>
		/// Преобразует Ascii_8 в Uni_16_Le.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Входная_Строка_Ascii_8">Входная строка Ascii_8</param>
		/// <param name="Выходной_Буфер_Uni_16_Le">Выходной буфер Uni_16_Le</param>
		/// <param name="Длина_Выходного_Буфера_В_Символах">Длина выходного буфера в символах Uni_16_Le</param>
		proc Ascii_8_В_Uni_16_Le(readonly ascii8 * readonly Входная_Строка_Ascii_8, uni_16_le * readonly Выходной_Буфер_Uni_16_Le, readonly uint Длина_Выходного_Буфера_В_Символах);




		/// <summary>
		/// Преобразует Uni_16_Le в Ascii_8.
		/// 
		/// Если значение символа Uni_16_Le больше 0xFF - выбрасывается Исключение_Строки.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Входная_Строка_Uni_16_Le">Входная строка Uni_16_Le</param>
		/// <param name="Выходной_Буфер_Ascii_8">Выходной буфер Ascii_8</param>
		/// <param name="Длина_Выходного_Буфера_В_Байтах">Длина выходного буфера в байтах</param>
		proc Uni_16_Le_В_Ascii_8(readonly uni_16_le * readonly Входная_Строка_Uni_16_Le, ascii8 * readonly Выходной_Буфер_Ascii_8, readonly uint Длина_Выходного_Буфера_В_Байтах);




		/// <summary>
		/// Преобразует Uni_16_Le в Uni_8.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Входная_Строка_Uni_16_Le">Входная строка Uni_16_Le</param>
		/// <param name="Выходной_Буфер_Uni_8">Выходной буфер Uni_8</param>
		/// <param name="Длина_Выходного_Буфера_В_Байтах">Длина выходного буфера в байтах</param>
		proc Uni_16_Le_В_Uni_8(readonly uni_16_le * readonly Входная_Строка_Uni_16_Le, byte * readonly Выходной_Буфер_Uni_8, readonly uint Длина_Выходного_Буфера_В_Байтах);




		/// <summary>
		/// Преобразует Ascii_8 в Uni_8.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Входная_Строка_Ascii_8">Входная строка Ascii_8</param>
		/// <param name="Выходной_Буфер_Uni_8">Выходной буфер Uni_8</param>
		/// <param name="Длина_Выходного_Буфера_В_Байтах">Длина выходного буфера в байтах</param>
		proc Ascii_8_В_Uni_8(readonly ascii8 * readonly Входная_Строка_Ascii_8, byte * readonly Выходной_Буфер_Uni_8, readonly uint Длина_Выходного_Буфера_В_Байтах);




		/// <summary>
		/// Преобразует строку в int32.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в int32</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число int32</returns>
		int32 Строка_В_Int32(readonly uni_16_le * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в int32.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в int32</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число int32</returns>
		int32 Строка_В_Int32(readonly ascii8 * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в uint32.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в uint32</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число uint32</returns>
		uint32 Строка_В_Uint32(readonly uni_16_le * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в uint32.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в uint32</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число uint32</returns>
		uint32 Строка_В_Uint32(readonly ascii8 * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в int64.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в int64</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число int64</returns>
		int64 Строка_В_Int64(readonly uni_16_le * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в int64.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в int64</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число int64</returns>
		int64 Строка_В_Int64(readonly ascii8 * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в uint64.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в uint64</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число uint64</returns>
		uint64 Строка_В_Uint64(readonly uni_16_le * readonly Строка, readonly uint8 Основание);




		/// <summary>
		/// Преобразует строку в uint64.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		/// 
		/// <param name="Строка">Строка, которая будет преобразовываться в uint64</param>
		/// <param name="Основание">Основание системы счисления: 2...36</param>
		/// 
		/// <returns>Число uint64</returns>
		uint64 Строка_В_Uint64(readonly ascii8 * readonly Строка, readonly uint8 Основание);
	}




	/// <summary>
	/// UTF-8
	/// </summary>
	namespace Uni_8
	{
		/// <summary>
		/// Возвращает длину строки UTF-8 в байтах, не считая завершающий нулевой байт
		/// </summary>
		uint Длина_В_Байтах(readonly byte * readonly Строка_Uni_8);
	}




	/// <summary>
	/// UTF-16 LE
	/// </summary>
	namespace Uni_16_Le
	{
		/// <summary>
		/// Возвращает длину строки UTF-16 LE в символах, не считая завершающий нулевой символ
		/// </summary>
		uint Длина_В_Символах(readonly uni_16_le * readonly Строка_Uni_16_Le);




		/// <summary>
		/// Добавляет строку UTF-16 LE в конец Назначения.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		proc Добавить_В_Конец(uni_16_le * readonly Назначение, readonly uint Длина_Буфера_Назначения_В_Символах, readonly uni_16_le * readonly Добавить_В_Конец);




		/// <summary>
		/// Возвращает true, если строки одинаковые.
		/// Возвращает false, если строки различаются.
		/// 
		/// Сравнение точное - регистр имеет значение.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		bool Одинаковые(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1);




		/// <summary>
		/// Возвращает true, если строки различаются.
		/// Возвращает false, если строки одинаковые.
		/// 
		/// Сравнение точное - регистр имеет значение.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		bool Различаются(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1);




		/// <summary>
		/// Ищет первое вхождение указанной Подстроки в Строку, и возвращает указатель на это вхождение.
		/// Возвращает null, если вхождение Подстроки не найдено.
		/// Если Подстрока - это пустая строка, возвращает указатель на начало Строки.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		readonly uni_16_le * Найти_Первое_Вхождение(readonly uni_16_le * readonly Строка, readonly uni_16_le * readonly Подстрока);




		/// <summary>
		/// Ищет первое вхождение указанной Подстроки в Строку, и возвращает указатель на это вхождение.
		/// Возвращает null, если вхождение Подстроки не найдено.
		/// Если Подстрока - это пустая строка, возвращает указатель на начало Строки.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		uni_16_le * Найти_Первое_Вхождение(uni_16_le * readonly Строка, readonly uni_16_le * readonly Подстрока);




		/// <summary>
		/// Проверяет корректность суррогатных пар.
		/// 
		/// В случае некорректной суррогатной пары выбрасывает Исключение_Строки.
		/// </summary>
		proc Проверить_Корректность_Суррогатных_Пар(readonly uni_16_le * readonly Строка);




		/// <summary>
		/// Читает строку UTF-16 LE из файла и возвращает указатель на неё.
		/// 
		/// Этот указатель гарантированно не равен null.
		/// 
		/// Этот буфер нужно освободить.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// 
		/// Строка завершена нулевым символом.
		/// 
		/// Опциональный маркер кодировки UTF-16 LE в строку не попадает.
		/// 
		/// Проверяет корректность суррогатных пар.
		/// </summary>
		uni_16_le * Прочитать_Из_Файла(readonly uni_16_le * readonly Путь);
	}




	/// <summary>
	/// ASCII8
	/// </summary>
	namespace Ascii_8
	{
		/// <summary>
		/// Возвращает длину строки ASCII8 в байтах, не считая завершающий нулевой байт
		/// </summary>
		uint Длина_В_Байтах(readonly ascii8 * readonly Строка_Ascii_8);




		/// <summary>
		/// Добавляет строку ASCII8 в конец Назначения.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		proc Добавить_В_Конец(ascii8 * readonly Назначение, readonly uint Длина_Буфера_Назначения_В_Байтах, readonly ascii8 * readonly Добавить_В_Конец);




		/// <summary>
		/// Возвращает true, если строки одинаковые.
		/// Возвращает false, если строки различаются.
		/// 
		/// Сравнение точное - регистр имеет значение.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		bool Одинаковые(readonly ascii8 * readonly Строка_0, readonly ascii8 * readonly Строка_1);




		/// <summary>
		/// Возвращает true, если строки различаются.
		/// Возвращает false, если строки одинаковые.
		/// 
		/// Сравнение точное - регистр имеет значение.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		bool Различаются(readonly ascii8 * readonly Строка_0, readonly ascii8 * readonly Строка_1);




		/// <summary>
		/// Ищет первое вхождение указанной Подстроки в Строку, и возвращает указатель на это вхождение.
		/// Возвращает null, если вхождение Подстроки не найдено.
		/// Если Подстрока - это пустая строка, возвращает указатель на начало Строки.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		readonly ascii8 * Найти_Первое_Вхождение(readonly ascii8 * readonly Строка, readonly ascii8 * readonly Подстрока);




		/// <summary>
		/// Ищет первое вхождение указанной Подстроки в Строку, и возвращает указатель на это вхождение.
		/// Возвращает null, если вхождение Подстроки не найдено.
		/// Если Подстрока - это пустая строка, возвращает указатель на начало Строки.
		/// 
		/// В случае ошибки выбрасывает Исключение_Строки.
		/// </summary>
		ascii8 * Найти_Первое_Вхождение(ascii8 * readonly Строка, readonly ascii8 * readonly Подстрока);
	}




	/// <summary>
	/// Searches for memory in memory. Returns pointer if block is found, null otherwise.
	/// </summary>
	extern "C" byte * memory_search(readonly byte * memory, readonly uint memory_length, readonly byte * readonly search, readonly uint search_length);




	uint16 swap16(readonly uint16 value);

	uint32 swap32(readonly uint32 value);

	uint64 swap64(readonly uint64 value);
}




/// <summary>
/// Память
/// </summary>
namespace Память
{
	/// <summary>
	/// Заполняет память нулями
	/// </summary>
	/// 
	/// <param name="Назначение">Адрес в памяти</param>
	/// <param name="Длина">Длина в байтах</param>
	proc Обнулить(generic * readonly Назначение, readonly uint Длина);




	/// <summary>
	/// Копирует память.
	/// 
	/// Области памяти должны не перекрываться.
	/// </summary>
	/// 
	/// <param name="Назначение">Адрес назначения</param>
	/// <param name="Источник">Адрес источника</param>
	/// <param name="Длина">Длина в байтах</param>
	proc Копировать(generic * readonly Назначение, readonly generic * readonly Источник, readonly uint Длина);
}
