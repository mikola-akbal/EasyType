#include "framework.h"
#include "Hook.Controller.h"
#include "Окно_Коммуникации.h"
#include "Dll_С_Хуками.h"
#include "Хуки.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\strings.h"

#include "units\unique.instance.h"




namespace Хук_Контроллер
{
	HINSTANCE Описатель_Экземпляра = null;




	static bool Инициализировать()
	{
		errors_initialize();

		if (!executable_initialize()) return false;




		return true;
	}




	static proc Освободить()
	{
		Окно_Коммуникации::Закрыть();

		Хуки::Убрать();

		Dll_С_Хуками::Освободить();




		executable_release();

		errors_release();
	}




	static proc Главная_Функция(HINSTANCE hInstance)
	{
		Описатель_Экземпляра = hInstance;




		do
		{
			if (Инициализировать() == false) break;

			if (unique_instance_in_logon_session_acquire() == false) break;

			if (Dll_С_Хуками::Загрузить() == false) break;

			if (Окно_Коммуникации::Создать() == false) break;

			if (Хуки::Установить() == false) break;




			MSG Сообщение;

			while (GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				TranslateMessage(&Сообщение);

				DispatchMessageW(&Сообщение);
			}

		} while (false);




		Освободить();
	}
}






int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
					 _In_opt_ HINSTANCE hPrevInstance,
					 _In_ LPWSTR lpCmdLine,
					 _In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	Хук_Контроллер::Главная_Функция(hInstance);




	return 0;
}
