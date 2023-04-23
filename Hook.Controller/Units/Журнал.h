#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Журнал
/// </summary>
namespace Журнал
{
	/// <summary>
	/// Исключение журнала
	/// </summary>
	class Исключение_Журнала : public Исключение
	{
		public: Исключение_Журнала() : Исключение()
		{
			Имя_Типа = L"Исключение_Журнала";
		}
	};




	/// <summary>
	/// Для ассемблерных модулей, которым требуется имя ASCII
	/// </summary>
	extern "C" proc journal_record(readonly ascii8 * readonly Строка);




	/// <summary>
	/// Записывает в Журнал информацию об Исключении
	/// </summary>
	proc Запись_Исключения(readonly::Исключение * readonly Исключение);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	proc Запись(readonly ascii8 * readonly Строка);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1,
		readonly ascii8 * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly ascii8 * readonly Строка_1,
		readonly ascii8 * readonly Строка_2,
		readonly ascii8 * readonly Строка_3
	);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	proc Запись(readonly uni_16_le * readonly Строка);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1
	);



	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4,
		readonly uni_16_le * readonly Строка_5
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_Uni_16_Le,
		readonly ascii8 * readonly Строка_Ascii_8
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly ascii8 * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly ascii8 * readonly Строка_0,
		readonly uint64 Число,
		readonly ascii8 * readonly Строка_1,
		readonly ascii8 * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичных представлений чисел
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uint64 Число_1
	);




	proc
	Запись_Число_Указатель
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly generic * readonly Указатель
	);




	proc Запись_Шестнадцатеричное(readonly ascii8 * readonly Строка, readonly uint64 value);

	proc Запись_Вещественное(readonly ascii8 * readonly Строка, readonly real64 value);

	proc Запись_Память(readonly ascii8 * readonly Строка, readonly byte * readonly Память, readonly uint Длина);




	proc Запись_Errno(readonly int Errno);

	proc Запись_Errno();




	proc Запись_GetLastError(readonly uint32 Последняя_Ошибка);

	proc Запись_GetLastError();




	proc Запись_Кода_И_Описания_Ошибки(readonly uint32 Код_Ошибки);

	proc Запись_Описания_Ошибки(readonly uint32 Код_Ошибки);

	proc Запись_Ошибки_Wsa();

	proc Запись_Ошибки_Общего_Диалога();
}
