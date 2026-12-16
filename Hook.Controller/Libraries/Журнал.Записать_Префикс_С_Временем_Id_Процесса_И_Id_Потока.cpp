namespace
Фреймворк
{
	#define _CRT_SECURE_NO_WARNINGS

	#define _CRT_NON_CONFORMING_SWPRINTFS




	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Stdio_H

		#define Stdio_H

		#include <stdio.h>

	#endif
}




#include "Журнал.h"
#include "Файл.h"
#include "Время.h"
#include "Процесс.h"
#include "Поток.h"




proc
Журнал::Записать_Префикс_С_Временем_Id_Процесса_И_Id_Потока(::Файл * readonly Файл)
{
	if (Файл == null)
	{
		Журнал::Исключение Исключение;

		Исключение.Сообщение = L"Файл == null";

		Исключение.Файл = __FILEW__;

		Исключение.Номер_Строки = __LINE__;

		throw Исключение;
	}




	Время::Поля
	Поля_Времени;

	Время::Текущее::Локальное(&Поля_Времени);




	readonly
	uint32
	Id_Процесса =
	Процесс::Id_Текущего();




	readonly
	uint32
	Id_Потока =
	Поток::Id_Текущего();




	readonly
	uint32
	Длина_Буфера_В_Байтах =
	1000;




	ascii7
	Буфер[Длина_Буфера_В_Байтах];




	Фреймворк::snprintf
	(
		Буфер,
		Длина_Буфера_В_Байтах,
		"%04u.%02u.%02u %02u:%02u:%02u.%03u - PID %u, TID %u - ",
		Поля_Времени.Год,
		Поля_Времени.Месяц,
		Поля_Времени.День,
		Поля_Времени.Час,
		Поля_Времени.Минута,
		Поля_Времени.Секунда,
		Поля_Времени.Миллисекунда,
		Id_Процесса,
		Id_Потока
	);




	// На всякий случай, финализируем конец буфера

	Буфер[Длина_Буфера_В_Байтах - 1] = 0;




	Файл->Записать
	(
		(readonly byte *)Буфер,											// readonly byte * readonly Буфер
		::Строка::Uni_8::Длина_В_Байтах((readonly byte *)Буфер)			// readonly uint Длина
	);
}
