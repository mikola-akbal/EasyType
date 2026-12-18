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




#include "Libraries\Журнал.h"




#include "EasyType.h"
#include "Иконка_Раскладки.h"




namespace
Иконка_Раскладки
{
	static
	struct
	{
		Фреймворк::HICON
		США =
		null;

		Фреймворк::HICON
		Россия =
		null;

		Фреймворк::HICON
		Украина =
		null;

		Фреймворк::HICON
		Португалия =
		null;

		Фреймворк::HICON
		Испания =
		null;

		Фреймворк::HICON
		Франция =
		null;

		Фреймворк::HICON
		Италия =
		null;

		Фреймворк::HICON
		Германия =
		null;

		Фреймворк::HICON
		Беларусь =
		null;

		Фреймворк::HICON
		Эстония =
		null;

		Фреймворк::HICON
		Финляндия =
		null;

		Фреймворк::HICON
		Венгрия =
		null;

		Фреймворк::HICON
		Латвия =
		null;

		Фреймворк::HICON
		Литва =
		null;

		Фреймворк::HICON
		Польша =
		null;

		Фреймворк::HICON
		Румыния =
		null;

		Фреймворк::HICON
		Словакия =
		null;

		Фреймворк::HICON
		Швеция =
		null;


		Фреймворк::HICON
		Неизвестная =
		null;
	}
	Иконки;




	static
	Фреймворк::HICON
	Взять
	(
		Фреймворк::HICON * readonly Описатель_Иконки,
		readonly uint16 Id_Ресурса
	)
	{
		if (*Описатель_Иконки != null)
		{
			return
			*Описатель_Иконки;
		}




		*Описатель_Иконки =
		Фреймворк::LoadIconW
		(
			EasyType::Описатель_Экземпляра,
			(readonly uni_16_le *)Id_Ресурса
		);

		if (*Описатель_Иконки == null)
		{
			Иконка_Раскладки::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadIconW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

			Исключение.Параметры_Указатели[1] = Описатель_Иконки;

			Исключение.Параметры_Uint64[0] = Id_Ресурса;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		*Описатель_Иконки;
	}




	Фреймворк::HICON
	Получить
	(
		readonly uint8 Id_Основного_Языка,
		readonly uint8 Id_Подъязыка
	)
	{
		branch (Id_Основного_Языка)
		{
			equal LANG_ENGLISH:
			{
				return Взять(&Иконки.США, IDI_USA);
			}

			equal LANG_RUSSIAN:
			{
				return Взять(&Иконки.Россия, IDI_RUSSIA);
			}

			equal LANG_UKRAINIAN:
			{
				return Взять(&Иконки.Украина, IDI_UKRAINE);
			}

			equal LANG_PORTUGUESE:
			{
				return Взять(&Иконки.Португалия, IDI_PORTUGAL);
			}

			equal LANG_SPANISH:
			{
				return Взять(&Иконки.Испания, IDI_SPAIN);
			}

			equal LANG_FRENCH:
			{
				return Взять(&Иконки.Франция, IDI_FRANCE);
			}

			equal LANG_ITALIAN:
			{
				return Взять(&Иконки.Италия, IDI_ITALY);
			}

			equal LANG_GERMAN:
			{
				return Взять(&Иконки.Германия, IDI_GERMANY);
			}

			equal LANG_BELARUSIAN:
			{
				return Взять(&Иконки.Беларусь, IDI_BELARUS);
			}

			equal LANG_ESTONIAN:
			{
				return Взять(&Иконки.Эстония, IDI_ESTONIA);
			}

			equal LANG_FINNISH:
			{
				return Взять(&Иконки.Финляндия, IDI_FINLAND);
			}

			equal LANG_HUNGARIAN:
			{
				return Взять(&Иконки.Венгрия, IDI_HUNGARY);
			}

			equal LANG_LATVIAN:
			{
				return Взять(&Иконки.Латвия, IDI_LATVIA);
			}

			equal LANG_LITHUANIAN:
			{
				return Взять(&Иконки.Литва, IDI_LITHUANIA);
			}

			equal LANG_POLISH:
			{
				return Взять(&Иконки.Польша, IDI_POLAND);
			}

			equal LANG_ROMANIAN:
			{
				return Взять(&Иконки.Румыния, IDI_ROMANIA);
			}

			equal LANG_SLOVAK:
			{
				return Взять(&Иконки.Словакия, IDI_SLOVAKIA);
			}

			equal LANG_SWEDISH:
			{
				return Взять(&Иконки.Швеция, IDI_SWEDEN);
			}
		}




		return Взять(&Иконки.Неизвестная, IDI_UNKNOWN);
	}




	Фреймворк::HICON
	Неизвестная()
	{
		return Взять(&Иконки.Неизвестная, IDI_UNKNOWN);
	}
}
