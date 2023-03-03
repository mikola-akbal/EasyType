#include "framework.h"

#include "EasyType.h"

#include "units\errors.h"




namespace Иконка_Раскладки
{
	static struct
	{
		HICON США = null;
		HICON Россия = null;
		HICON Украина = null;
		HICON Португалия = null;
		HICON Испания = null;
		HICON Франция = null;
		HICON Италия = null;
		HICON Германия = null;
		HICON Беларусь = null;
		HICON Эстония = null;
		HICON Финляндия = null;
		HICON Венгрия = null;
		HICON Латвия = null;
		HICON Литва = null;
		HICON Польша = null;
		HICON Румыния = null;
		HICON Словакия = null;
		HICON Швеция = null;

		HICON Неизвестно = null;
	} Иконки;




	static HICON Взять(HICON * Описатель_Иконки, uint16 Id_Ресурса)
	{
		if (*Описатель_Иконки)
		{
			return *Описатель_Иконки;
		}




		*Описатель_Иконки = LoadIconW(EasyType::Описатель_Экземпляра, MAKEINTRESOURCEW(Id_Ресурса));

		if (*Описатель_Иконки == null)
		{
			error_last();

			error_uint64(L"Иконка_Раскладки::Взять() - error in LoadIconW(Id_Ресурса). Id_Ресурса = ", Id_Ресурса);
		}




		return *Описатель_Иконки;
	}




	HICON Получить(uint8 Id_Основного_Языка, uint8 Id_Подъязыка)
	{
		switch (Id_Основного_Языка)
		{
			case LANG_ENGLISH:
			{
				return Взять(&Иконки.США, IDI_USA);
			}

			case LANG_RUSSIAN:
			{
				return Взять(&Иконки.Россия, IDI_RUSSIA);
			}

			case LANG_UKRAINIAN:
			{
				return Взять(&Иконки.Украина, IDI_UKRAINE);
			}

			case LANG_PORTUGUESE:
			{
				return Взять(&Иконки.Португалия, IDI_PORTUGAL);
			}

			case LANG_SPANISH:
			{
				return Взять(&Иконки.Испания, IDI_SPAIN);
			}

			case LANG_FRENCH:
			{
				return Взять(&Иконки.Франция, IDI_FRANCE);
			}

			case LANG_ITALIAN:
			{
				return Взять(&Иконки.Италия, IDI_ITALY);
			}

			case LANG_GERMAN:
			{
				return Взять(&Иконки.Германия, IDI_GERMANY);
			}

			case LANG_BELARUSIAN:
			{
				return Взять(&Иконки.Беларусь, IDI_BELARUS);
			}

			case LANG_ESTONIAN:
			{
				return Взять(&Иконки.Эстония, IDI_ESTONIA);
			}

			case LANG_FINNISH:
			{
				return Взять(&Иконки.Финляндия, IDI_FINLAND);
			}

			case LANG_HUNGARIAN:
			{
				return Взять(&Иконки.Венгрия, IDI_HUNGARY);
			}

			case LANG_LATVIAN:
			{
				return Взять(&Иконки.Латвия, IDI_LATVIA);
			}

			case LANG_LITHUANIAN:
			{
				return Взять(&Иконки.Литва, IDI_LITHUANIA);
			}

			case LANG_POLISH:
			{
				return Взять(&Иконки.Польша, IDI_POLAND);
			}

			case LANG_ROMANIAN:
			{
				return Взять(&Иконки.Румыния, IDI_ROMANIA);
			}

			case LANG_SLOVAK:
			{
				return Взять(&Иконки.Словакия, IDI_SLOVAKIA);
			}

			case LANG_SWEDISH:
			{
				return Взять(&Иконки.Швеция, IDI_SWEDEN);
			}
		}




		return Взять(&Иконки.Неизвестно, IDI_UNKNOWN);
	}




	HICON Неизвестная()
	{
		return Взять(&Иконки.Неизвестно, IDI_UNKNOWN);
	}
}
