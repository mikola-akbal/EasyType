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




#include "Libraries\Журнал.h"
#include "Libraries\Единственный_Экземпляр_Процесса.h"




#include "EasyType.exe.h"
#include "Системное_Окно.h"
#include "Изменилась_Раскладка_Клавиатуры.h"
#include "Иконка_В_Трее.h"
#include "События_Windows.h"
#include "Коммуникация_.h"
#include "Хук_Контроллеры.h"
#include "Периодический_Опрос.h"
#include "Окно_Переднего_Плана.h"




namespace
EasyType_Exe
{
	Фреймворк::HINSTANCE
	Описатель_Экземпляра =
	null;




	Фреймворк::HICON
	Иконка_Приложения =
	null;




	static
	proc
	Инициализировать()
	{
		EasyType_Exe::Иконка_Приложения =
		Фреймворк::LoadIconW
		(
			Описатель_Экземпляра,
			(readonly uni_16_le *)IDI_EASYTYPE_EXE
		);

		if (EasyType_Exe::Иконка_Приложения == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в LoadIconW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = EasyType_Exe::Описатель_Экземпляра;

			Исключение.Параметры_Uint64[0] = IDI_EASYTYPE_EXE;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	static
	proc
	Запустить()
	{
		EasyType_Exe::Инициализировать();

		Системное_Окно::Создать();

		Иконка_В_Трее::Создать();

		Коммуникация_::Создать_События();

		Изменилась_Раскладка_Клавиатуры::Запустить();

		Хук_Контроллеры::Запустить();

		События_Windows::Прослушивать();

		Периодический_Опрос::Запустить();

		Окно_Переднего_Плана::Обновить_Состояние_EasyType();
	}




	static
	proc
	Освободить()
	{
		Изменилась_Раскладка_Клавиатуры::Остановить();

		Периодический_Опрос::Остановить();

		События_Windows::Остановить_Прослушивание();

		Хук_Контроллеры::Остановить();

		Коммуникация_::Закрыть_События();

		Иконка_В_Трее::Освободить();

		Системное_Окно::Закрыть();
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
				L"EasyType.exe.{EA3E261D-6F6B-472F-A797-06BFDF28598A}";




				Единственный_Экземпляр_Процесса::Занять_В_Сеансе_По_Guid(Guid);
			}
			catch (readonly Единственный_Экземпляр_Процесса::Уже_Запущен &)
			{
				return;
			}




			EasyType_Exe::Описатель_Экземпляра = hInstance;




			Запустить();




			Фреймворк::MSG Сообщение;

			while (Фреймворк::GetMessageW(&Сообщение, nullptr, 0, 0))
			{
				Фреймворк::TranslateMessage(&Сообщение);

				Фреймворк::DispatchMessageW(&Сообщение);
			}




			EasyType_Exe::Освободить();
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
	_In_ int nCmdShow
)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	EasyType_Exe::Главная_Функция(hInstance);




	return 0;
}
