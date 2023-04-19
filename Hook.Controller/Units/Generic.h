#pragma once




namespace Framework
{
	#ifndef Stdint_H

		#define Stdint_H

		#include <stdint.h>

	#endif
}




/// <summary>
/// Байт.
/// 
/// Всегда имеет длину 8 бит.
/// 
/// Рассматривается как беззнаковое целое.
/// </summary>
typedef Framework::uint8_t byte;




/// <summary>
/// Знаковое целое длиной 8 бит
/// </summary>
typedef Framework::int8_t int8;




/// <summary>
/// Беззнаковое целое длиной 8 бит
/// </summary>
typedef Framework::uint8_t uint8;




/// <summary>
/// Знаковое целое длиной 16 бит
/// </summary>
typedef Framework::int16_t int16;




/// <summary>
/// Беззнаковое целое длиной 16 бит
/// </summary>
typedef Framework::uint16_t uint16;




/// <summary>
/// Знаковое целое длиной 32 бита
/// </summary>
typedef Framework::int32_t int32;




/// <summary>
/// Беззнаковое целое длиной 32 бита
/// </summary>
typedef Framework::uint32_t uint32;




/// <summary>
/// Знаковое целое длиной 64 бита
/// </summary>
typedef Framework::int64_t int64;




/// <summary>
/// Беззнаковое целое длиной 64 бита
/// </summary>
typedef Framework::uint64_t uint64;




/// <summary>
/// Маркер процедуры, т.е. функции, которая не возвращает значение
/// </summary>
/// 
/// <remarks>
/// В C5 не используется - для процедуры возвращаемое значение просто не указывается
/// </remarks>
typedef void proc;




/// <summary>
/// Общий указатель
/// </summary>
/// 
/// <remarks>
/// Используется в форме generic *
/// </remarks>
typedef void generic;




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
/// Вещественное число длиной 32 бита
/// </summary>
/// 
/// <remarks>
/// Определяется стандартом IEEE 754
/// </remarks>
typedef float real32;




/// <summary>
/// Вещественное число длиной 64 бита
/// </summary>
/// 
/// <remarks>
/// Определяется стандартом IEEE 754
/// </remarks>
typedef double real64;




#if defined(_WIN64)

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
	typedef int64 sint;




	/// <summary>
	/// Беззнаковое целое, имеющее длину общего/адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 64 бита.
	/// </summary>
	typedef uint64 uint;




	/// <summary>
	/// Максимальное значение, которое может содержать тип uint
	/// </summary>
	#define Максимальное_Значение_Uint ((uint)0xFFFFFFFFFFFFFFFF)

#else

	/// <summary>
	/// Знаковое целое, имеющее длину общего/адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 32 бита.
	/// </summary>
	/// 
	/// <remarks>
	/// Соответствует типу int языка C5.
	/// 
	/// C/C++ не позволяет определить тип с именем int.
	/// </remarks>
	typedef int32 sint;




	/// <summary>
	/// Беззнаковое целое, имеющее длину общего/адресного регистра целевого процессора.
	/// 
	/// Для данного процессора - 32 бита.
	/// </summary>
	typedef uint32 uint;




	/// <summary>
	/// Максимальное значение, которое может содержать тип uint
	/// </summary>
	#define Максимальное_Значение_Uint ((uint)0xFFFFFFFF)

#endif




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
/// Символ ASCII8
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
/// 
/// Служит для совместимости со старыми системами.
/// </remarks>
#define ascii8 char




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
