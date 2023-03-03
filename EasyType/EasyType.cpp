#include "framework.h"

#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Иконка_В_Трее.h"
#include "События_Windows.h"
#include "Контроллеры_Перехватчиков.h"
#include "Обновление_Индикации.h"
#include "Периодический_Опрос.h"
#include "Активация_Раскладки.h"

#include "units\errors.h"
#include "units\executable.h"
#include "units\window.functions.h"

#include "units\unique.instance.h"




namespace EasyType
{
	HINSTANCE Описатель_Экземпляра = null;

	HICON Иконка_Приложения = null;




	static bool Инициализировать()
	{
		errors_initialize();

		if (!executable_initialize()) return false;

		windows_initialize();




		EasyType::Иконка_Приложения = LoadIconW((HINSTANCE)Описатель_Экземпляра, MAKEINTRESOURCE(IDI_EASYTYPE));

		if (!EasyType::Иконка_Приложения)
		{
			error_last();

			error("EasyType::Инициализировать() - error in LoadIconW()");
		}




		return true;
	}




	static proc Освободить()
	{
//		Периодический_Опрос_Остановить();

		События_Windows::Остановить_Прослушивание();

		Контроллеры_Перехватчиков::Остановить();

		Иконка_В_Трее::Освободить();

		Окно_Коммуникации::Закрыть();

		Активация_Раскладки::Освободить();

//		Обновление_Индикации_Освободить();




		windows_release();

		executable_release();

		errors_release();
	}




	static
	proc
	Первичное_Отображение_Иконки()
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




		Активация_Раскладки::Произошла(Id_Потока);
	}




	static proc Главная_Функция(HINSTANCE hInstance)
	{
		EasyType::Описатель_Экземпляра = hInstance;




		do
		{
			if (!EasyType::Инициализировать()) break;

			if (!unique_instance_in_logon_session_acquire()) break;

//			Обновление_Индикации_Инициализировать();

			if (!Окно_Коммуникации::Создать()) break;

			if (!Иконка_В_Трее::Создать()) break;

			if (!Активация_Раскладки::Инициализировать()) break;

			if (!Контроллеры_Перехватчиков::Запустить()) break;

			if (!События_Windows::Прослушивать()) break;

//			if (!Периодический_Опрос_Запустить()) break;

			Первичное_Отображение_Иконки();




			MSG Сообщение;

			while (GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				TranslateMessage(&Сообщение);

				DispatchMessageW(&Сообщение);
			}

		} while (false);




		EasyType::Освободить();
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




	EasyType::Главная_Функция(hInstance);




	return 0;
}
