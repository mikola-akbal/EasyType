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
#include "Файл.h"
#include "Строка.h"
#include "Семафор.h"




/// <summary>
/// Журнал
/// </summary>
/// 
/// <remarks>
/// Интерфейсные функции Журнала.
/// 
/// Все интерфейсные функции Журнала должны съедать все исключения.
/// </remarks>
namespace
Журнал
{
	/// <summary>
	/// Записывает в Журнал информацию об Исключении
	/// </summary>
	proc
	Запись_Исключение(readonly ::Исключение * readonly Исключение);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	proc
	Запись(readonly ascii7 * readonly Строка);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2,
		readonly ascii7 * readonly Строка_3
	);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	proc
	Запись(readonly uni_16_le * readonly Строка);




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
		readonly ascii7 * readonly Строка_Ascii_7
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления числа
	/// </summary>
	proc
	Запись
	(
		readonly ascii7 * readonly Строка,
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
		readonly ascii7 * readonly Строка_0,
		readonly uint64 Число,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2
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




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичных представлений чисел
	/// </summary>
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uint64 Число_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uint64 Число_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления указателя
	/// </summary>
	proc
	Запись_Указатель
	(
		readonly uni_16_le * readonly Строка,
		readonly generic * readonly Указатель
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк, десятичного представления числа и шестнадцатеричного представления указателя
	/// </summary>
	proc
	Запись_Число_Указатель
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly generic * readonly Указатель
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления числа
	/// </summary>
	proc
	Запись_Шестнадцатеричное
	(
		readonly ascii7 * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления числа
	/// </summary>
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и шестнадцатеричного представления числа
	/// </summary>
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и шестнадцатеричного представления числа
	/// </summary>
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления вещественного числа
	/// </summary>
	proc
	Запись_Вещественное
	(
		readonly ascii7 * readonly Строка,
		readonly real64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и содержимого памяти в шестнадцатеричном виде
	/// </summary>
	proc
	Запись_Память
	(
		readonly uni_16_le * readonly Строка,
		readonly byte * readonly Память,
		readonly uint Длина
	);




	/// <summary>
	/// Записывает в Журнал информацию об ошибке errno
	/// </summary>
	proc
	Запись_Errno(readonly int Errno);




	/// <summary>
	/// Записывает в Журнал информацию об ошибке errno
	/// </summary>
	proc
	Запись_Errno();




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке Windows
	/// </summary>
	proc
	Запись_GetLastError(readonly uint32 GetLastError);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке Windows
	/// </summary>
	proc
	Запись_GetLastError();




	/// <summary>
	/// Записывает в Журнал код и описание ошибки
	/// </summary>
	proc
	Запись_Код_И_Описание_Ошибки(readonly uint32 Код_Ошибки);




	/// <summary>
	/// Записывает в Журнал описание ошибки
	/// </summary>
	proc
	Запись_Описание_Ошибки(readonly uint32 Код_Ошибки);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке WSA
	/// </summary>
	proc
	Запись_WSAGetLastError(readonly int32 WSAGetLastError);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке WSA
	/// </summary>
	proc
	Запись_WSAGetLastError();




	/// <summary>
	/// Записывает в Журнал информацию об ошибке общего диалога
	/// </summary>
	proc
	Запись_CommDlgExtendedError();




	/// <summary>
	/// Записывает в Журнал информацию об оконном сообщении
	/// </summary>
	proc
	Запись_Оконное_Сообщение
	(
		readonly Фреймворк::HWND Описатель_Окна,
		readonly Фреймворк::UINT Сообщение,
		readonly Фреймворк::WPARAM wParam,
		readonly Фреймворк::LPARAM lParam
	);
};
