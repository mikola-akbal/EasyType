#include "framework.h"

#include "units\generic.h"
#include "units\execute.h"
#include "units\errors.h"
#include "units\threads.h"
#include "units\memory.h"
#include "units\time.h"
#include "units\mutex.h"

#include "..\Коммуникация\Коммуникация.h"




namespace Хук_Контроллеры
{
	bool Запустить()
	{
		bool Результат = true;

		if (execute(L"Hook.Controller.64.exe") == false)
		{
			Результат = false;
		}

		if (execute(L"Hook.Controller.32.exe") == false)
		{
			Результат = false;
		}




		return Результат;
	}




	/// <summary>
	/// Окно контроллера
	/// </summary>
	namespace Окно_Контроллера
	{
		static proc Отправить_Сообщение(const wchar_t * Имя_Оконного_Класса, UINT Сообщение)
		{
			HWND Окно_Контроллера = FindWindowW(Имя_Оконного_Класса, null);

			if (Окно_Контроллера == null)
			{
				error(L"Хук_Контроллеры::Окно_Контроллера::Отправить_Сообщение() - FindWindowW() не нашла окно контроллера");

				return;
			}




			SendMessageW(Окно_Контроллера, Сообщение, 0, 0);
		}
	}




	proc Остановить()
	{
		Окно_Контроллера::Отправить_Сообщение(Хук_Контроллер_64_Имя_Оконного_Класса, WM_CLOSE);

		Окно_Контроллера::Отправить_Сообщение(Хук_Контроллер_32_Имя_Оконного_Класса, WM_CLOSE);
	}
}
