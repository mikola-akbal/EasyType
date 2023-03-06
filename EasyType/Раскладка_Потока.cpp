#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\mutex.h"

#include "Иконка_В_Трее.h"
#include "Хук_Контроллеры.h"




namespace Раскладка_Потока
{
	proc
	Обновить_Состояние_EasyType(DWORD Id_Потока)
	{
		HKL Раскладка_Клавиатуры = GetKeyboardLayout(Id_Потока);

		/* В документации по GetKeyboardLayout() ошибки в исполнении этой функции не указаны.
		*  Похоже, что последняя ошибка не устанавливается.
		*/
		if (Раскладка_Клавиатуры == 0)
		{
			error_last();

			error(L"Раскладка_Потока::Обновить_Состояние_EasyType() - ошибка в GetKeyboardLayout()");

			return;
		}




		Иконка_В_Трее::Установить(Раскладка_Клавиатуры);
	}
}
