#include "framework.h"

#include "units\errors.h"

#include "..\Коммуникация\Коммуникация.h"




static
HWND
Последний_Описатель_Окна_EasyType = null;




static
HWND
Найти_Окно_EasyType()
{
	HWND Окно_EasyType = FindWindowW(Easy_Type_Имя_Оконного_Класса, null);

	if (Окно_EasyType == null) {
		error_last();

		error(L"Найти_Окно_EasyType() - не найдено окно с классом \"", Easy_Type_Имя_Оконного_Класса, L"\"");

		return null;
	}




	return Окно_EasyType;
}




static
HWND
Получить_Описатель_Окна_EasyType()
{
	if (Последний_Описатель_Окна_EasyType == null)
	{
		Последний_Описатель_Окна_EasyType = Найти_Окно_EasyType();

		return Последний_Описатель_Окна_EasyType;
	}




	const int Длина_Буфера = 100;

	wchar_t Имя_Оконного_Класса[Длина_Буфера];




	int Длина_Имени_Оконного_Класса = GetClassNameW(
		Последний_Описатель_Окна_EasyType,	// [in]  HWND   hWnd
		Имя_Оконного_Класса,				// [out] LPTSTR lpClassName
		Длина_Буфера						// [in]  int    nMaxCount
	);

	// Если получить имя оконного класса не удалось
	if (Длина_Имени_Оконного_Класса == 0)
	{
		DWORD Последняя_Ошибка = GetLastError();

		// Видимо, этого окна уже нет
		if (Последняя_Ошибка == ERROR_INVALID_HANDLE)
		{
			Последний_Описатель_Окна_EasyType = Найти_Окно_EasyType();

			return Последний_Описатель_Окна_EasyType;
		}




		error_last();

		error(L"Получить_Описатель_Окна_EasyType() - ошибка в GetClassNameW(Последний_Описатель_Окна_EasyType)");




		Последний_Описатель_Окна_EasyType = Найти_Окно_EasyType();

		return Последний_Описатель_Окна_EasyType;
	}




	Имя_Оконного_Класса[Длина_Буфера - 1] = 0;

	if (wcscmp(Имя_Оконного_Класса, Easy_Type_Имя_Оконного_Класса) != 0)
	{
		Последний_Описатель_Окна_EasyType = Найти_Окно_EasyType();

		return Последний_Описатель_Окна_EasyType;
	}




	return Последний_Описатель_Окна_EasyType;
}




bool Отправить_Сообщение_Окну_EasyType(UINT Сообщение, WPARAM wParam, LPARAM lParam)
{
	HWND Окно_EasyType = Получить_Описатель_Окна_EasyType();

	if (Окно_EasyType == null) {
		error(L"Отправить_Сообщение_Окну_EasyType() - Окно_EasyType == null");

		return false;
	}




	SendNotifyMessageA(
		Окно_EasyType,	// [in] HWND   hWnd
		Сообщение,		// [in] UINT   Msg
		wParam,			// [in] WPARAM wParam
		lParam			// [in] LPARAM lParam
	);

	return true;
}




bool Отправить_Сообщение_Окну_EasyType(UINT Сообщение)
{
	return Отправить_Сообщение_Окну_EasyType(Сообщение, 0, 0);
}
