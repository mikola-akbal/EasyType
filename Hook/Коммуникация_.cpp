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




#include "Libraries\Generic.h"
#include "Libraries\Сокет.h"
#include "Libraries\Поток.h"
#include "Libraries\Журнал.h"
#include "Libraries\Строка.h"
#include "Libraries\Событие.h"




#include "..\Коммуникация\Коммуникация.h"




#include "Коммуникация_.h"




namespace
Коммуникация_
{
	proc
	Отправить_Сообщение_Изменилась_Раскладка_Клавиатуры()
	{
		Событие::Описатель
		Описатель_События =
		Событие::Открыть
		(
			Коммуникация::EasyType::Имя_События_Изменилась_Раскладка_Клавиатуры,	// readonly uni_16_le * readonly Имя
			Событие::Доступ::Изменение_Состояния									// readonly Событие::Доступ Доступ
		);




		Событие::Установить(Описатель_События);




		Событие::Закрыть(Описатель_События);
	}
}
