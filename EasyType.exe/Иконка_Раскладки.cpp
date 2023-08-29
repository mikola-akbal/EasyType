namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Журнал.h"




#include "EasyType.exe.h"




namespace
Иконка_Раскладки
{
	static
	struct
	{
		Framework::HICON США = null;

		Framework::HICON Россия = null;

		Framework::HICON Украина = null;

		Framework::HICON Португалия = null;

		Framework::HICON Испания = null;

		Framework::HICON Франция = null;

		Framework::HICON Италия = null;

		Framework::HICON Германия = null;

		Framework::HICON Беларусь = null;

		Framework::HICON Эстония = null;

		Framework::HICON Финляндия = null;

		Framework::HICON Венгрия = null;

		Framework::HICON Латвия = null;

		Framework::HICON Литва = null;

		Framework::HICON Польша = null;

		Framework::HICON Румыния = null;

		Framework::HICON Словакия = null;

		Framework::HICON Швеция = null;




		Framework::HICON Неизвестная = null;
	} Иконки;




	static
	Framework::HICON
	Взять
	(
		Framework::HICON * readonly Описатель_Иконки,
		readonly uint16 Id_Ресурса
	)
	{
		if (*Описатель_Иконки != null)
		{
			return *Описатель_Иконки;
		}




		*Описатель_Иконки = Framework::LoadIconW
		(
			EasyType_Exe::Описатель_Экземпляра,
			(readonly uni_16_le *)Id_Ресурса
		);

		if (*Описатель_Иконки == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadIconW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

			Исключение.Параметры_Указатели[1] = Описатель_Иконки;

			Исключение.Параметры_Uint64[0] = Id_Ресурса;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return *Описатель_Иконки;
	}




	Framework::HICON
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




	Framework::HICON
	Неизвестная()
	{
		return Взять(&Иконки.Неизвестная, IDI_UNKNOWN);
	}
}
