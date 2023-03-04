#include "framework.h"

#include "units\generic.h"

#include "Иконка_В_Трее.h"
#include "Раскладка_Потока.h"




namespace Окно_Переднего_Плана
{
	proc Обновить_Состояние_EasyType()
	{
		HWND Окно_Переднего_Плана = GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		*/
		if (Окно_Переднего_Плана == null)
		{
			Иконка_В_Трее::Установить_Неизвестную();

			return;
		}




		DWORD Id_Потока = GetWindowThreadProcessId
		(
			Окно_Переднего_Плана,	// [in] HWND hWnd
			null					// [out, optional] LPDWORD lpdwProcessId
		);




		Раскладка_Потока::Обновить_Состояние_EasyType(Id_Потока);
	}
}
