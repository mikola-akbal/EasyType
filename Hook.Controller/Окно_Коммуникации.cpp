#include "framework.h"

#include "Hook.Controller.h"
#include "Перехватчики.h"

#include "units\errors.h"
#include "units\strings.h"

#include "..\Коммуникация\Коммуникация.h"




namespace Окно_Коммуникации
{
	#if defined(_WIN64)
		#define Имя_Оконного_Класса Контроллер_Перехватчика_64_Имя_Оконного_Класса
	#else
		#define Имя_Оконного_Класса Контроллер_Перехватчика_32_Имя_Оконного_Класса
	#endif




	static ATOM Window_Class_Atom = null;

	static HWND Описатель = null;




	static
	LRESULT
	CALLBACK
	Оконная_Процедура(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
	{
		switch (Message)
		{
			case WM_УСТАНОВИТЬ_ПЕРЕХВАТЧИКИ:
			{
				bool Результат = Перехватчики::Установить();




				if (Результат == true)
				{
					return LRESULT_УСПЕХ;
				}
				else
				{
					return LRESULT_НЕУДАЧА;
				}
			}




			case WM_УБРАТЬ_ПЕРЕХВАТЧИКИ:
			{
				bool Результат = Перехватчики::Убрать();




				if (Результат == true)
				{
					return LRESULT_УСПЕХ;
				}
				else
				{
					return LRESULT_НЕУДАЧА;
				}
			}




			case WM_DESTROY:
			{
				Перехватчики::Убрать();

				PostQuitMessage(0);

				break;
			}




			default:
			{
				return DefWindowProc(hWnd, Message, wParam, lParam);
			}
		}




		return 0;
	}




	static bool Зарегистрировать_Оконный_Класс()
	{
		WNDCLASSEXW WindowClassEx;

		memset(&WindowClassEx, 0, sizeof(WNDCLASSEX));

		WindowClassEx.cbSize = sizeof(WNDCLASSEX);

		WindowClassEx.style = CS_HREDRAW | CS_VREDRAW;
		WindowClassEx.lpfnWndProc = Оконная_Процедура;
		WindowClassEx.hInstance = Контроллер_Перехватчиков::Описатель_Экземпляра;
		WindowClassEx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
		WindowClassEx.lpszClassName = Имя_Оконного_Класса;




		Window_Class_Atom = RegisterClassExW(&WindowClassEx);

		if (!Window_Class_Atom)
		{
			error_last();

			error(L"Окно_Коммуникации::Зарегистрировать_Оконный_Класс() - error in RegisterClassExW(&WindowClassEx)");

			return false;
		}




		return true;
	}




	bool Создать()
	{
		if (!Зарегистрировать_Оконный_Класс())
		{
			return false;
		}




		Описатель = CreateWindowW(Имя_Оконного_Класса, L"", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, Контроллер_Перехватчиков::Описатель_Экземпляра, nullptr);

		if (!Описатель)
		{
			error_last();

			error(L"Окно_Коммуникации::Создать() - error in CreateWindowW(Имя_Оконного_Класса, ...)");

			return false;
		}




		return true;
	}




	proc Закрыть()
	{
		if (Описатель)
		{
			DestroyWindow(Описатель);

			Описатель = null;
		}




		if (Window_Class_Atom)
		{
			if (!UnregisterClassW(Имя_Оконного_Класса, Контроллер_Перехватчиков::Описатель_Экземпляра))
			{
				error_last();

				error(L"Окно_Коммуникации::Закрыть() - error in UnregisterClassW(Имя_Оконного_Класса, Описатель_Экземпляра)");
			}

			Window_Class_Atom = null;
		}
	}
}
