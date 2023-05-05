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




static
proc
Главная_Функция()
{
	try
	{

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




	Главная_Функция();




	return 0;
}
