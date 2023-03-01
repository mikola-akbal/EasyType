#include "framework.h"
#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Иконка_В_Трее.h"
#include "События_Windows.h"
#include "Контроллеры_Перехватчиков.h"
#include "Update.h"
#include "Периодический_Опрос.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\window.functions.h"

#include "units\unique.instance.h"




HINSTANCE Instance_Handle = null;

HICON Application_Icon = null;




static bool Initialize() {
	errors_initialize();
	if (!executable_initialize()) return false;
	windows_initialize();

	Application_Icon = LoadIconW((HINSTANCE)Instance_Handle, MAKEINTRESOURCE(IDI_EASYTYPE));
	if (!Application_Icon) {
		error_last();
		error("Initialize() - error in LoadIconW()");
	}

	return true;
}




static proc Release() {
	Периодический_Опрос_Остановить();
	События_Windows_Прекратить_Прослушивание();
	Контроллеры_Перехватчиков_Остановить();
	Освободить_Иконку_В_Трее();
	Окно_Коммуникации_Закрыть();
	Update_Release();

	windows_release();
	executable_release();
	errors_release();
}




int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
					 _In_opt_ HINSTANCE hPrevInstance,
					 _In_ LPWSTR lpCmdLine,
					 _In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	Instance_Handle = hInstance;

	do {
		if (!Initialize()) break;

		if (!unique_instance_in_logon_session_acquire()) break;

		Update_Initialize();

		if (!Окно_Коммуникации_Создать()) break;

		if (!Создать_Иконку_В_Трее()) break;

		if (!Контроллеры_Перехватчиков_Запустить()) break;

		if (!События_Windows_Прослушивать()) break;

		if (!Периодический_Опрос_Запустить()) break;

		Update();

		MSG Message;
		while (GetMessageW(&Message, nullptr, 0, 0))
		{
			TranslateMessage(&Message);
			DispatchMessageW(&Message);
		}
	} while (0);

	Release();

	return 0;
}
