#include "framework.h"

#include "Hook.Controller.h"
#include "Окно_Коммуникации.h"
#include "Dll_С_Перехватчиками.h"
#include "Перехватчики.h"

#include "units\unique.instance.h"




namespace Контроллер_Перехватчиков
{
	HINSTANCE Описатель_Экземпляра = null;




	static proc Главная_Функция(HINSTANCE hInstance)
	{
		Описатель_Экземпляра = hInstance;




		do
		{
			if (unique_instance_in_logon_session_acquire() == false) break;

			if (Dll_С_Перехватчиками::Загрузить() == false) break;

			if (Окно_Коммуникации::Создать() == false) break;




			MSG Сообщение;

			while (GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				TranslateMessage(&Сообщение);

				DispatchMessageW(&Сообщение);
			}

		} while (false);




		Окно_Коммуникации::Закрыть();

		Перехватчики::Убрать();

		Dll_С_Перехватчиками::Освободить();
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




	Контроллер_Перехватчиков::Главная_Функция(hInstance);




	return 0;
}
