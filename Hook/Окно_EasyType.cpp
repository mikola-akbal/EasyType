namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"
#include "Units\Строка.h"




#include "..\Коммуникация\Коммуникация.h"

#include "Окно_EasyType.h"




namespace Окно_EasyType
{
	/// <summary>
	/// Последний описатель окна EasyType
	/// </summary>
	static
	Framework::HWND
	Последний_Описатель = null;




	/// <summary>
	/// Находит окно EasyType и возвращает его описатель, который гарантированно не равен null.
	/// 
	/// В случае, если окно не найдено, выбрасывает Исключение_Окна_EasyType.
	/// </summary>
	static
	Framework::HWND
	Найти_Окно_EasyType()
	{
		Framework::HWND Описатель_Окна = Framework::FindWindowW(EasyType_Имя_Оконного_Класса, null);

		if (Описатель_Окна == null)
		{
			Исключение_Окна_EasyType Исключение_Окна_EasyType;

			Исключение_Окна_EasyType.Сообщение = L"Не найдено окно с указанным классом";

			Исключение_Окна_EasyType.GetLastError = Framework::GetLastError();

			Исключение_Окна_EasyType.Параметры_Uni_16_Le[0] = EasyType_Имя_Оконного_Класса;

			Исключение_Окна_EasyType.Файл = __FILEW__;

			Исключение_Окна_EasyType.Номер_Строки = __LINE__;

			throw Исключение_Окна_EasyType;
		}




		return Описатель_Окна;
	}




	/// <summary>
	/// Получает и возвращает описатель окна EasyType, который гарантированно не равен null.
	/// 
	/// В случае ошибки или если окно не найдено, выбрасывает Исключение_Окна_EasyType.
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




		readonly uint Длина_Буфера_В_Символах = 200;

		uni_16_le Имя_Оконного_Класса[Длина_Буфера_В_Символах];




		readonly int Длина_Имени_Оконного_Класса = GetClassNameW
		(
			Последний_Описатель,		// [in]  HWND   hWnd
			Имя_Оконного_Класса,		// [out] LPTSTR lpClassName
			Длина_Буфера_В_Символах		// [in]  int    nMaxCount
		);

		// Если получить имя оконного класса не удалось
		if (Длина_Имени_Оконного_Класса == 0)
		{
			Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

			// Видимо, этого окна уже нет

			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				Последний_Описатель = Найти_Окно_EasyType();

				return Последний_Описатель;
			}




			Исключение_Окна_EasyType Исключение_Окна_EasyType;

			Исключение_Окна_EasyType.Сообщение = L"Ошибка в GetClassNameW()";

			Исключение_Окна_EasyType.GetLastError = Framework::GetLastError();

			Исключение_Окна_EasyType.Параметры_Указатели[0] = Последний_Описатель;

			Исключение_Окна_EasyType.Параметры_Указатели[1] = Имя_Оконного_Класса;

			Исключение_Окна_EasyType.Параметры_Uint[0] = Длина_Буфера_В_Символах;

			Исключение_Окна_EasyType.Файл = __FILEW__;

			Исключение_Окна_EasyType.Номер_Строки = __LINE__;

			throw Исключение_Окна_EasyType;
		}




		// На всякий случай, завершаем буфер нулевым символом

		Имя_Оконного_Класса[Длина_Буфера_В_Символах - 1] = 0;




		if (Строка::Uni_16_Le::Различаются(Имя_Оконного_Класса, EasyType_Имя_Оконного_Класса))
		{
			Последний_Описатель = Найти_Окно_EasyType();

			return Последний_Описатель;
		}




		return Последний_Описатель;
	}




	proc
	Отправить_Сообщение(readonly Framework::UINT Сообщение, readonly Framework::WPARAM wParam, readonly Framework::LPARAM lParam)
	{
		Framework::HWND Окно_EasyType = Получить_Окно_EasyType();




		// SendNotifyMessageW() не дожидается обработки сообщения, а возвращает управление сразу

		Framework::BOOL Результат = Framework::SendNotifyMessageW
		(
			Окно_EasyType,		// [in] HWND   hWnd
			Сообщение,			// [in] UINT   Msg
			wParam,				// [in] WPARAM wParam
			lParam				// [in] LPARAM lParam
		);

		if (!Результат)
		{
			Исключение_Окна_EasyType Исключение_Окна_EasyType;

			Исключение_Окна_EasyType.Сообщение = L"Ошибка в SendNotifyMessageW()";

			Исключение_Окна_EasyType.GetLastError = Framework::GetLastError();

			Исключение_Окна_EasyType.Параметры_Указатели[0] = Окно_EasyType;

			Исключение_Окна_EasyType.Параметры_Uint64[0] = Сообщение;

			Исключение_Окна_EasyType.Параметры_Uint[0] = wParam;

			Исключение_Окна_EasyType.Параметры_Uint[1] = lParam;

			Исключение_Окна_EasyType.Файл = __FILEW__;

			Исключение_Окна_EasyType.Номер_Строки = __LINE__;

			throw Исключение_Окна_EasyType;
		}
	}




	proc
	Отправить_Сообщение(readonly Framework::UINT Сообщение)
	{
		Отправить_Сообщение(Сообщение, 0, 0);
	}
}
