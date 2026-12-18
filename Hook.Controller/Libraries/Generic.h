#pragma once




namespace
Фреймворк
{
	#ifndef Stdint_H

		#define Stdint_H

		#include <stdint.h>

	#endif
}




/// <summary>
/// Нулевой указатель
/// </summary>
#define null (0)




/// <summary>
/// Оператор, возвращающий длину объекта в байтах
/// </summary>
#define length sizeof




/// <summary>
/// Оператор, возвращающий большее из двух значений
/// </summary>
#define greater(first, second) (((first) > (second))?(first):(second))




/// <summary>
/// Оператор, возвращающий меньшее из двух значений
/// </summary>
#define less(first, second) (((first) < (second))?(first):(second))




/// <summary>
/// Оператор, возвращающий количество элементов массива
/// </summary>
#define elemscount(array) (length(array) / length(array[0]))




/// <summary>
/// Оператор, возвращающий смещение члена в структурном типе в байтах
/// </summary>
#define offset(type, member) ((uint)&(((type *)0)->member))




/// <summary>
/// Модификатор вставки тела функции вместо вызова
/// </summary>
#define inlay inline




/// <summary>
/// Модификатор "только чтение"
/// </summary>
#define readonly const




/// <summary>
/// Оператор ветвления
/// </summary>
#define branch switch




/// <summary>
/// Оператор ветви
/// </summary>
#define equal case




/// <summary>
/// Оператор ветви для других значений
/// </summary>
#define other default




// Заменить "public:" на "public" в модификаторах доступа не удаётся по той причине,
// что этот модификатор используется и без двоеточия. Например, при наследовании класса.
// 
// #define public public:




/// <summary>
/// Символ UTF-16 LE
/// </summary>
/// 
/// <remarks>
/// Слитное написание uni16le читается с трудом по причине близости формы символов "i", "1", "l"
/// </remarks>
#define uni_16_le wchar_t




/// <summary>
/// Символ ASCII7
/// </summary>
/// 
/// <remarks>
/// 8 бит, младшие 7 бит которого содержат код Unicode.
/// Старший бит должен быть равен 0.
/// 
/// Отличается от Microsoft C/C++ char тем, что не может содержать расширенные символы ASCII,
/// принадлежащие множеству кодовых таблиц.
/// 
/// Отличие от char в том, что кодировка ASCII7 имеет полную определённость.
/// 
/// Служит для совместимости со старыми системами.
/// </remarks>
#define ascii7 char




/// <summary>
/// Макрос, формирующий выражение, дающее доступ к члену через смещение.
/// 
/// Полезен для установки readonly-полей.
/// </summary>
/// 
/// <remarks>
/// Примеры:
/// 
/// memberbyoffset(Указатель_На_Экземпляр, Имя_Члена, Тип_Экземпляра, Тип_Члена) = Значение;
/// 
/// memberbyoffset(Экземпляр, Путь, Файл_Процесса, uni_16_le *) = Путь;
/// </remarks>
#define Доступ_К_Члену_Через_Смещение(instance_pointer, member_name, instance_type, member_type) (*(member_type *)((byte *)(instance_pointer) + offset(instance_type, member_name)))




/// <summary>
/// Байт.
/// 
/// Всегда имеет длину 8 бит.
/// 
/// Рассматривается как беззнаковое целое.
/// </summary>
typedef
Фреймворк::uint8_t
byte;




/// <summary>
/// Знаковое целое длиной 8 бит
/// </summary>
typedef
Фреймворк::int8_t
int8;




/// <summary>
/// Максимальное положительное значение, которое может содержать тип int8
/// </summary>
#define Максимальное_Значение_Int8 ((int8)0x7F)




/// <summary>
/// Беззнаковое целое длиной 8 бит
/// </summary>
typedef
Фреймворк::uint8_t
uint8;




/// <summary>
/// Максимальное значение, которое может содержать тип uint8
/// </summary>
#define Максимальное_Значение_Uint8 ((uint8)0xFF)




/// <summary>
/// Знаковое целое длиной 16 бит
/// </summary>
typedef
Фреймворк::int16_t
int16;




/// <summary>
/// Максимальное положительное значение, которое может содержать тип int16
/// </summary>
#define Максимальное_Значение_Int16 ((int16)0x7FFF)




/// <summary>
/// Беззнаковое целое длиной 16 бит
/// </summary>
typedef
Фреймворк::uint16_t
uint16;




/// <summary>
/// Максимальное значение, которое может содержать тип uint16
/// </summary>
#define Максимальное_Значение_Uint16 ((uint16)0xFFFF)




/// <summary>
/// Знаковое целое длиной 32 бита
/// </summary>
typedef
Фреймворк::int32_t
int32;




/// <summary>
/// Максимальное положительное значение, которое может содержать тип int32
/// </summary>
#define Максимальное_Значение_Int32 ((int32)0x7FFFFFFF)




/// <summary>
/// Беззнаковое целое длиной 32 бита
/// </summary>
typedef
Фреймворк::uint32_t
uint32;




/// <summary>
/// Максимальное значение, которое может содержать тип uint32
/// </summary>
#define Максимальное_Значение_Uint32 ((uint32)0xFFFFFFFF)




/// <summary>
/// Знаковое целое длиной 64 бита
/// </summary>
typedef
Фреймворк::int64_t
int64;




/// <summary>
/// Максимальное положительное значение, которое может содержать тип int64
/// </summary>
#define Максимальное_Значение_Int64 ((int64)0x7FFFFFFFFFFFFFFF)




/// <summary>
/// Беззнаковое целое длиной 64 бита
/// </summary>
typedef
Фреймворк::uint64_t
uint64;




/// <summary>
/// Максимальное значение, которое может содержать тип uint64
/// </summary>
#define Максимальное_Значение_Uint64 ((uint64)0xFFFFFFFFFFFFFFFF)




/// <summary>
/// Маркер процедуры, т.е. функции, которая не возвращает значение
/// </summary>
/// 
/// <remarks>
/// В C5 не используется - для процедуры возвращаемое значение просто не указывается
/// </remarks>
typedef
void
proc;




/// <summary>
/// Общий указатель
/// </summary>
/// 
/// <remarks>
/// Используется в форме generic *
/// </remarks>
typedef
void
generic;




/// <summary>
/// Вещественное число длиной 32 бита
/// </summary>
/// 
/// <remarks>
/// Определяется стандартом IEEE 754
/// </remarks>
typedef
float
real32;




/// <summary>
/// Вещественное число длиной 64 бита
/// </summary>
/// 
/// <remarks>
/// Определяется стандартом IEEE 754
/// </remarks>
typedef
double
real64;




#if defined(_M_AMD64)

	/// <summary>
	/// Знаковое целое, имеющее длину общего/адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 64 бита.
	/// </summary>
	/// 
	/// <remarks>
	/// Соответствует типу int языка C5.
	/// 
	/// C/C++ не позволяет определить тип с именем int.
	/// </remarks>
	typedef
	int64
	sint;




	/// <summary>
	/// Беззнаковое целое, имеющее длину общего / адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 64 бита.
	/// </summary>
	typedef
	uint64
	uint;




	/// <summary>
	/// Максимальное значение, которое может содержать тип uint
	/// </summary>
	#define Максимальное_Значение_Uint ((uint)Максимальное_Значение_Uint64)

#elif defined(_M_IX86)

	/// <summary>
	/// Знаковое целое, имеющее длину общего / адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 32 бита.
	/// </summary>
	/// 
	/// <remarks>
	/// Соответствует типу int языка C5.
	/// 
	/// C/C++ не позволяет определить тип с именем int.
	/// </remarks>
	typedef
	int32
	sint;




	/// <summary>
	/// Беззнаковое целое, имеющее длину общего/адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 32 бита.
	/// </summary>
	typedef
	uint32
	uint;




	/// <summary>
	/// Максимальное значение, которое может содержать тип uint
	/// </summary>
	#define Максимальное_Значение_Uint ((uint)Максимальное_Значение_Uint32)

#endif
