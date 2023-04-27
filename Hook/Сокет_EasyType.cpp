namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"
#include "Units\Сокет.h"
#include "Units\Поток.h"
#include "Units\Журнал.h"




#include "..\Коммуникация\Коммуникация.h"




namespace Сокет_EasyType
{
	static
	readonly
	uint32
	Адрес_Коммуникации =
	Строка::Преобразование::Строка_В_Адрес(Коммуникация::Адрес);




	static
	proc
	Отправить_Сообщение
	(
		readonly byte * readonly Буфер,
		readonly uint32 Длина
	)
	{
		::Сокет *
		Сокет = null;




		#define Освободить_Сокет()							\
			if (Сокет != null)								\
			{												\
				Сокет->Остановить_Приём_И_Передачу();		\
															\
				Сокет->Закрыть();							\
															\
				delete Сокет;								\
			}												\




		try
		{
			Сокет =
			new
			::Сокет
			(
				::Сокет::Семья::IPv4,			// readonly int32 Семья
				::Сокет::Тип::Датаграмма,		// readonly int32 Тип
				::Сокет::Протокол::UDP			// readonly int32 Протокол
			);




			Сокет->Назначить_Локальный_Адрес_И_Порт
			(
				Адрес_Коммуникации,			// readonly uint32 Адрес
				0							// readonly uint16 Порт
			);




			Сокет->Отправить
			(
				Адрес_Коммуникации,					// readonly uint32 Адрес
				Коммуникация::EasyType::Порт,		// readonly uint16 Порт
				Буфер,								// readonly byte * readonly Датаграмма
				Длина								// readonly uint32 Длина
			);




			Освободить_Сокет();
		}
		catch (...)
		{
			Освободить_Сокет();

			throw;
		}
	}




	proc
	Отправить_Сообщение_Изменилась_Раскладка_Клавиатуры()
	{
		Коммуникация::EasyType::Изменилась_Раскладка_Клавиатуры
		Изменилась_Раскладка_Клавиатуры;




		readonly
		uint32
		Id_Текущего_Потока =
		Поток::Id_Текущего();




		Изменилась_Раскладка_Клавиатуры.Id_Потока = Id_Текущего_Потока;




		readonly
		Framework::HKL
		Раскладка_Клавиатуры =
		Framework::GetKeyboardLayout
		(
			0		// [in] DWORD idThread - The identifier of the thread to query, or 0 for the current thread
		);

		// В документации по GetKeyboardLayout() ошибки в исполнении этой функции не указаны,
		// но практика показывает, что она может возвращать 0.
		// Последняя ошибка, при этом, устанавливается в ERROR_ALREADY_EXISTS.

		if (Раскладка_Клавиатуры == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в GetKeyboardLayout()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Uint64[0] = Id_Текущего_Потока;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			// Вместо выбрасывания исключения записываем информацию о нём здесь и продолжаем исполнение -
			// чтобы EasyType был отправлен хотя бы Id потока ввода

			Журнал::Запись_Исключение(&Исключение);
		}




		// HKL is the input locale identifier for the thread.
		// The low word contains a Language Identifier for the input language
		// and the high word contains a device handle to the physical layout of the keyboard.

		Изменилась_Раскладка_Клавиатуры.Раскладка_Клавиатуры = (uint32)(uint)Раскладка_Клавиатуры;




		readonly
		uint8
		Битность =
			#if defined(_WIN64)
				64
			#else
				32
			#endif
		;

		Изменилась_Раскладка_Клавиатуры.Битность = Битность;




		Отправить_Сообщение
		(
			(readonly byte *)&Изменилась_Раскладка_Клавиатуры,			// readonly byte * readonly Буфер
			length(Изменилась_Раскладка_Клавиатуры)						// readonly uint32 Длина
		);
	}
}
