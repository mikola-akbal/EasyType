namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Журнал.h"
#include "Libraries\Поток.h"




#include "..\Коммуникация\Коммуникация.h"




namespace Close
{
	static
	proc
	Отправить_Сообщение_WM_CLOSE(readonly Framework::HWND Описатель)
	{
		if (Описатель == null)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Описатель == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		Framework::LRESULT
		Результат =
		Framework::SendMessageW
		(
			Описатель,		// [in] HWND   hWnd
			WM_CLOSE,		// [in] UINT   Msg
			0,				// [in] WPARAM wParam
			0				// [in] LPARAM lParam
		);




		// WM_CLOSE - If an application processes this message, it should return zero

		if (Результат != 0)
		{
			Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(WM_CLOSE)";

			Исключение.GetLastError = Framework::GetLastError();

			Исключение.Параметры_Указатели[0] = Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	static
	Framework::HWND
	Найти_Окно(readonly uni_16_le * readonly Имя_Оконного_Класса)
	{
		readonly
		Framework::HWND
		Описатель =
		Framework::FindWindowW
		(
			Имя_Оконного_Класса,		// [in, optional] LPCWSTR lpClassName
			null						// [in, optional] LPCWSTR lpWindowName
		);




		return Описатель;
	}




	static
	proc
	Главная_Функция()
	{
		try
		{
			readonly
			Framework::HWND
			Окно_EasyType =
			Найти_Окно(Коммуникация::EasyType_Exe::Имя_Оконного_Класса);




			if (Окно_EasyType != null)
			{
				Отправить_Сообщение_WM_CLOSE(Окно_EasyType);
			}




			// Делаем паузу, давая EasyType-у возможность корректно завершить работу хук-контроллеров

			Поток::Сон(200);




			readonly
			Framework::HWND
			Окно_Хук_Контроллера_64 =
			Найти_Окно(Коммуникация::Хук_Контроллер::_64::Имя_Оконного_Класса);




			if (Окно_Хук_Контроллера_64 != null)
			{
				Отправить_Сообщение_WM_CLOSE(Окно_Хук_Контроллера_64);
			}




			readonly
			Framework::HWND
			Окно_Хук_Контроллера_32 =
			Найти_Окно(Коммуникация::Хук_Контроллер::_32::Имя_Оконного_Класса);




			if (Окно_Хук_Контроллера_32 != null)
			{
				Отправить_Сообщение_WM_CLOSE(Окно_Хук_Контроллера_32);
			}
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
	UNREFERENCED_PARAMETER(hInstance);
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);




	Close::Главная_Функция();




	return 0;
}
