namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Единственный_Экземпляр_Процесса.h"
#include "Units\Журнал.h"




#include "Hook.Controller.h"
#include "Окно_Коммуникации.h"
#include "Сокет_Коммуникации.h"
#include "Dll_С_Хуками.h"
#include "Хуки.h"




namespace Хук_Контроллер
{
	Framework::HINSTANCE
	Описатель_Экземпляра = null;




	static
	proc
	Запустить()
	{
		Dll_С_Хуками::Загрузить();

		Окно_Коммуникации::Создать();

		Сокет_Коммуникации::Запустить();
	}




	static
	proc
	Освободить()
	{
		Окно_Коммуникации::Закрыть();

		Сокет_Коммуникации::Остановить();

		Хуки::Убрать();

		Dll_С_Хуками::Освободить();
	}




	static
	proc
	Главная_Функция(readonly Framework::HINSTANCE hInstance)
	{
		try
		{
			try
			{
				Единственный_Экземпляр_Процесса::Занять_В_Сеансе();
			}
			catch (readonly Единственный_Экземпляр_Процесса::Уже_Запущен &)
			{
				return;
			}




			Хук_Контроллер::Описатель_Экземпляра = hInstance;




			Запустить();




			Framework::MSG Сообщение;

			while (Framework::GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				Framework::TranslateMessage(&Сообщение);

				Framework::DispatchMessageW(&Сообщение);
			}




			Освободить();
		}
		catch (readonly Исключение & Исключение)
		{
			Журнал::Запись_Исключение(&Исключение);

			// Съедаем исключение
		}
		catch (...)
		{
			Журнал::Запись(L"Исключение ...");

			Журнал::Запись(L"Файл = ", __FILEW__);

			Журнал::Запись(L"Номер строки = ", __LINE__);

			// Съедаем исключение
		}
	}
}




int
APIENTRY
wWinMain
(
	_In_ Framework::HINSTANCE hInstance,
	_In_opt_ Framework::HINSTANCE hPrevInstance,
	_In_ Framework::LPWSTR lpCmdLine,
	_In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	Хук_Контроллер::Главная_Функция(hInstance);




	return 0;
}
