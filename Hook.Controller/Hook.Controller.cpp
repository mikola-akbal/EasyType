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




#include "Libraries\Единственный_Экземпляр_Процесса.h"
#include "Libraries\Журнал.h"




#include "Hook.Controller.h"
#include "Системное_Окно.h"
#include "Сокет_Коммуникации.h"
#include "Dll_С_Хуками.h"
#include "Хуки.h"




namespace Хук_Контроллер
{
	Фреймворк::HINSTANCE
	Описатель_Экземпляра = null;




	static
	proc
	Запустить()
	{
		Dll_С_Хуками::Загрузить();

		Системное_Окно::Создать();

		Сокет_Коммуникации::Запустить();
	}




	static
	proc
	Освободить()
	{
		Системное_Окно::Закрыть();

		Сокет_Коммуникации::Остановить();

		Хуки::Убрать();

		Dll_С_Хуками::Освободить();
	}




	static
	proc
	Главная_Функция(readonly Фреймворк::HINSTANCE hInstance)
	{
		try
		{
			try
			{
				readonly
				uni_16_le *
				readonly
				Guid =

					#if defined(_M_AMD64)
						L"Hook.Controller.64.exe.{2517622D-EAFC-434E-A17C-4427AAB10235}"
					#elif defined(_M_IX86)
						L"Hook.Controller.32.exe.{E1EEB4F5-72D5-457E-80B4-7431BF268E8A}"
					#endif

				;




				Единственный_Экземпляр_Процесса::Занять_В_Сеансе_По_Guid(Guid);
			}
			catch (readonly Единственный_Экземпляр_Процесса::Уже_Запущен &)
			{
				return;
			}




			Хук_Контроллер::Описатель_Экземпляра = hInstance;




			Запустить();




			Фреймворк::MSG Сообщение;

			while (Фреймворк::GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				Фреймворк::TranslateMessage(&Сообщение);

				Фреймворк::DispatchMessageW(&Сообщение);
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
	_In_ Фреймворк::HINSTANCE hInstance,
	_In_opt_ Фреймворк::HINSTANCE hPrevInstance,
	_In_ Фреймворк::LPWSTR lpCmdLine,
	_In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	Хук_Контроллер::Главная_Функция(hInstance);




	return 0;
}
