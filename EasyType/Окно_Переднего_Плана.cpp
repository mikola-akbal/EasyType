#include "framework.h"

#include "units\generic.h"

#include "Иконка_В_Трее.h"
#include "Состояние_EasyType.h"




namespace Окно_Переднего_Плана
{
	proc Обновить_Состояние_EasyType()
	{
		HWND Окно_Переднего_Плана = GetForegroundWindow();

		/* The foreground window can be NULL in certain circumstances,
		 * such as when a window is losing activation
		 * 
		 * В этом случае, оставляем иконку без изменений.
		 * Иначе, при сворачивании окна мелькает иконка неизвестной раскладки.
		 * Что отвлекает внимание. Что несущественно, потому что при сворачивании окна ввода нет.
		*/
		if (Окно_Переднего_Плана == null)
		{
			return;
		}




		DWORD Id_Потока = GetWindowThreadProcessId
		(
			Окно_Переднего_Плана,	// [in] HWND hWnd
			null					// [out, optional] LPDWORD lpdwProcessId
		);




		Состояние_EasyType::Обновить(Id_Потока);
	}
}
