namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Журнал.h"
#include "Units\Единственный_Экземпляр_Процесса.h"




#include "EasyType.h"
#include "Окно_Коммуникации.h"
#include "Сокет_Коммуникации.h"
#include "Иконка_В_Трее.h"
#include "События_Windows.h"
#include "Хук_Контроллеры.h"
#include "Периодический_Опрос.h"
#include "Состояние_EasyType.h"
#include "Окно_Переднего_Плана.h"




namespace EasyType
{
	Framework::HINSTANCE
	Описатель_Экземпляра = null;




	Framework::HICON
	Иконка_Приложения = null;




	static
	proc
	Инициализировать()
	{
		EasyType::Иконка_Приложения = Framework::LoadIconW
		(
			Описатель_Экземпляра,
			(readonly uni_16_le *)IDI_EASYTYPE
		);

		if (EasyType::Иконка_Приложения == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadIconW()";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

			Исключение.Параметры_Uint64[0] = IDI_EASYTYPE;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	static
	proc
	Запустить()
	{
		EasyType::Инициализировать();

		Окно_Коммуникации::Создать();

		Иконка_В_Трее::Создать();

		Состояние_EasyType::Инициализировать();

		Сокет_Коммуникации::Запустить();

		Хук_Контроллеры::Запустить();

		События_Windows::Прослушивать();

		Периодический_Опрос::Запустить();

		Окно_Переднего_Плана::Обновить_Состояние_EasyType();
	}




	static
	proc
	Освободить()
	{
		Сокет_Коммуникации::Остановить();

		Периодический_Опрос::Остановить();

		События_Windows::Остановить_Прослушивание();

		Хук_Контроллеры::Остановить();

		Иконка_В_Трее::Освободить();

		Окно_Коммуникации::Закрыть();

		Состояние_EasyType::Освободить();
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




			EasyType::Описатель_Экземпляра = hInstance;




			Запустить();




			Framework::MSG Сообщение;

			while (Framework::GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				Framework::TranslateMessage(&Сообщение);

				Framework::DispatchMessageW(&Сообщение);
			}




			EasyType::Освободить();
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
	_In_ int nCmdShow
)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	EasyType::Главная_Функция(hInstance);




	return 0;
}
