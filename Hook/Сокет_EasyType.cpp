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




#include "..\Коммуникация\Коммуникация.h"




namespace Сокет_EasyType
{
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




			readonly
			uint32
			Адрес_Коммуникации =
			Строка::Преобразование::Строка_В_Адрес(Коммуникация::Адрес);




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




		Отправить_Сообщение
		(
			(readonly byte *)&Изменилась_Раскладка_Клавиатуры,			// readonly byte * readonly Буфер
			length(Изменилась_Раскладка_Клавиатуры)						// readonly uint32 Длина
		);
	}
}
