namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Units\errors.h"

#include "..\Коммуникация\Коммуникация.h"




namespace Окно_EasyType
{
	/// <summary>
	/// Последний описатель окна EasyType
	/// </summary>
	static
	Framework::HWND
	Последний_Описатель = null;




	/// <summary>
	/// Найти окно EasyType
	/// </summary>
	static
	Framework::HWND
	Найти_Окно_EasyType()
	{
		Framework::HWND Описатель_Окна = Framework::FindWindowW(EasyType_Имя_Оконного_Класса, null);

		if (Описатель_Окна == null)
		{
			error_last();

			error(L"Окно_EasyType::Найти_Окно_EasyType() - не найдено окно с классом \"", EasyType_Имя_Оконного_Класса, L"\"");

			return null;
		}




		return Описатель_Окна;
	}




	/// <summary>
	/// Получает и возвращает описатель окна EasyType
	/// </summary>
	static
	Framework::HWND
	Получить_Окно_EasyType()
	{
		if (Последний_Описатель == null)
		{
			Последний_Описатель = Найти_Окно_EasyType();

			return Последний_Описатель;
		}




		readonly int Длина_Буфера = 100;

		uni_16_le Имя_Оконного_Класса[Длина_Буфера];




		int Длина_Имени_Оконного_Класса = GetClassNameW
		(
			Последний_Описатель,	// [in]  HWND   hWnd
			Имя_Оконного_Класса,	// [out] LPTSTR lpClassName
			Длина_Буфера			// [in]  int    nMaxCount
		);

		// Если получить имя оконного класса не удалось
		if (Длина_Имени_Оконного_Класса == 0)
		{
			Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

			// Видимо, этого окна уже нет
			if (Последняя_Ошибка == ERROR_INVALID_HANDLE)
			{
				Последний_Описатель = Найти_Окно_EasyType();

				return Последний_Описатель;
			}




			error_last();

			error(L"Окно_EasyType::Получить_Окно_EasyType() - ошибка в GetClassNameW(Окно_EasyType::Последний_Описатель)");




			Последний_Описатель = Найти_Окно_EasyType();

			return Последний_Описатель;
		}




		Имя_Оконного_Класса[Длина_Буфера - 1] = 0;

		if (Framework::wcscmp(Имя_Оконного_Класса, EasyType_Имя_Оконного_Класса) != 0)
		{
			Последний_Описатель = Найти_Окно_EasyType();

			return Последний_Описатель;
		}




		return Последний_Описатель;
	}




	bool Отправить_Сообщение(Framework::UINT Сообщение, Framework::WPARAM wParam, Framework::LPARAM lParam)
	{
		Framework::HWND Окно_EasyType = Получить_Окно_EasyType();

		if (Окно_EasyType == null)
		{
			error(L"Окно_EasyType::Отправить_Сообщение() - Окно_EasyType == null");

			return false;
		}




		// SendNotifyMessageW() не дожидается обработки сообщения, а возвращает управление сразу

		Framework::BOOL Результат = Framework::SendNotifyMessageW
		(
			Окно_EasyType,	// [in] HWND   hWnd
			Сообщение,		// [in] UINT   Msg
			wParam,			// [in] WPARAM wParam
			lParam			// [in] LPARAM lParam
		);

		if (!Результат)
		{
			error_last();

			error(L"Окно_EasyType::Отправить_Сообщение() - ошибка в SendNotifyMessageW()");

			return false;
		}




		return true;
	}




	bool Отправить_Сообщение(Framework::UINT Сообщение)
	{
		return Отправить_Сообщение(Сообщение, 0, 0);
	}
}
