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
#include "Libraries\Строка.h"
#include "Libraries\Память.h"




#include "..\Коммуникация\Коммуникация.h"




#include "EasyType.h"
#include "Системное_Окно.h"
#include "Диалог_О_Программе.h"
#include "Иконка_В_Трее.h"
#include "Состояние_EasyType.h"
#include "Окно_Переднего_Плана.h"




namespace
Системное_Окно
{
	/// <summary>
	/// Флаг, показывающий, что системное окно создано
	/// </summary>
	static
	bool
	Создано =
	false;




	/// <summary>
	/// Описатель системного окна
	/// </summary>
	Фреймворк::HWND
	Описатель =
	null;




	/// <summary>
	/// Меню в трее
	/// </summary>
	namespace
	Меню_В_Трее
	{
		/// <summary>
		/// Описатель меню в трее
		/// </summary>
		static
		Фреймворк::HMENU
		Описатель =
		null;




		static
		proc
		Инициализировать()
		{
			Меню_В_Трее::Описатель =
			Фреймворк::LoadMenuW
			(
				EasyType::Описатель_Экземпляра,
				(readonly uni_16_le *)IDR_TRAYMENU
			);

			if (Меню_В_Трее::Описатель == null)
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в LoadMenuW()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

				Исключение.Параметры_Uint64[0] = IDR_TRAYMENU;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		static
		proc
		Освободить()
		{
			if (Меню_В_Трее::Описатель != null)
			{
				readonly
				Фреймворк::BOOL
				Результат =
				DestroyMenu(Меню_В_Трее::Описатель);

				if (!Результат)
				{
					Системное_Окно::Исключение Исключение;

					Исключение.Сообщение = L"Ошибка в DestroyMenu()";

					Исключение.GetLastError = Фреймворк::GetLastError();

					Исключение.Параметры_Указатели[0] = Меню_В_Трее::Описатель;

					Исключение.Файл = __FILEW__;

					Исключение.Номер_Строки = __LINE__;

					throw Исключение;
				}




				Меню_В_Трее::Описатель = null;
			}
		}




		static
		proc
		Отобразить()
		{
			readonly
			Фреймворк::HMENU
			Подменю =
			GetSubMenu(Меню_В_Трее::Описатель, 0);

			if (Подменю == null)
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetSubMenu()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Меню_В_Трее::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::POINT
			Точка;




			Фреймворк::BOOL
			Результат =
			Фреймворк::GetCursorPos(&Точка);

			if (!Результат)
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в GetCursorPos()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = &Точка;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Если не сделать окном переднего плана,
			// менюшка не будет исчезать при клике вне её

			Результат =
			SetForegroundWindow(Системное_Окно::Описатель);

			if (!Результат)
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в SetForegroundWindow()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Системное_Окно::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Результат =
			TrackPopupMenu
			(
				Подменю,
				TPM_RIGHTBUTTON,
				Точка.x,
				Точка.y,
				0,
				Системное_Окно::Описатель,
				NULL
			);

			if (!Результат)
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в TrackPopupMenu()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Подменю;

				Исключение.Параметры_Указатели[1] = Системное_Окно::Описатель;

				Исключение.Параметры_Uint64[0] = Точка.x;

				Исключение.Параметры_Uint64[1] = Точка.y;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}
	}




	static
	Фреймворк::LRESULT
	CALLBACK
	Оконная_Процедура
	(
		Фреймворк::HWND hWnd,
		Фреймворк::UINT Message,
		Фреймворк::WPARAM wParam,
		Фреймворк::LPARAM lParam
	)
	{
		branch (Message)
		{
			equal
			Коммуникация::EasyType::Сообщение_Из_Трея:
			{
				if (lParam == WM_RBUTTONUP)
				{
					try
					{
						Меню_В_Трее::Отобразить();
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

				break;
			}




			equal
			WM_COMMAND:
			{
				readonly
				Фреймворк::WORD
				Команда =
				(uint16)
				wParam;




				branch (Команда)
				{
					equal
					IDCLOSE:
					{
						try
						{
							Системное_Окно::Отправить_Сообщение_WM_CLOSE();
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




						break;
					}




					equal
					ID_MENU_ITEM_ABOUT:
					{
						try
						{
							Диалог_О_Программе::Показать();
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




						break;
					}




					other:
					{
						return
						DefWindowProc(hWnd, Message, wParam, lParam);
					}
				}




				break;
			}




			equal
			WM_DESTROY:
			{
				Фреймворк::PostQuitMessage(0);

				break;
			}




			other:
			{
				return
				DefWindowProc(hWnd, Message, wParam, lParam);
			}
		}




		return 0;
	}




	static
	proc
	Зарегистрировать_Оконный_Класс()
	{
		Фреймворк::WNDCLASSEXW
		Window_Class_Ex;

		Память::Обнулить(&Window_Class_Ex, length(Фреймворк::WNDCLASSEX));




		Window_Class_Ex.cbSize = length(Фреймворк::WNDCLASSEX);

		Window_Class_Ex.style = CS_HREDRAW | CS_VREDRAW;

		Window_Class_Ex.lpfnWndProc = Оконная_Процедура;

		Window_Class_Ex.hInstance = EasyType::Описатель_Экземпляра;

		Window_Class_Ex.hbrBackground = (Фреймворк::HBRUSH)(COLOR_WINDOW + 1);

		Window_Class_Ex.lpszClassName = Коммуникация::EasyType::Имя_Оконного_Класса;




		readonly
		Фреймворк::ATOM
		Window_Class_Atom =
		Фреймворк::RegisterClassExW(&Window_Class_Ex);

		if (Window_Class_Atom == null)
		{
			Системное_Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в RegisterClassExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = &Window_Class_Ex;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	proc
	Создать()
	{
		if (Создано == true)
		{
			return;
		}




		Зарегистрировать_Оконный_Класс();




		Системное_Окно::Описатель =
		Фреймворк::CreateWindowExW
		(
			0,													// [in]           DWORD     dwExStyle
			Коммуникация::EasyType::Имя_Оконного_Класса,		// [in, optional] LPCWSTR   lpClassName
			null,												// [in, optional] LPCWSTR   lpWindowName
			WS_OVERLAPPEDWINDOW,								// [in]           DWORD     dwStyle
			CW_USEDEFAULT,										// [in]           int       X
			0,													// [in]           int       Y
			CW_USEDEFAULT,										// [in]           int       nWidth
			0,													// [in]           int       nHeight
			nullptr,											// [in, optional] HWND      hWndParent
			nullptr,											// [in, optional] HMENU     hMenu
			EasyType::Описатель_Экземпляра,						// [in, optional] HINSTANCE hInstance
			nullptr												// [in, optional] LPVOID    lpParam
		);

		if (Системное_Окно::Описатель == null)
		{
			Системное_Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateWindowExW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Коммуникация::EasyType::Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Меню_В_Трее::Инициализировать();




		Создано =
		true;
	}




	proc
	Закрыть()
	{
		if (Создано == false)
		{
			return;
		}




		Меню_В_Трее::Освободить();




		Фреймворк::BOOL
		Результат =
		Фреймворк::DestroyWindow(Системное_Окно::Описатель);

		if (!Результат)
		{
			readonly
			Фреймворк::DWORD
			Последняя_Ошибка =
			Фреймворк::GetLastError();

			if (Последняя_Ошибка == ERROR_INVALID_WINDOW_HANDLE)
			{
				// Окно уже закрыто сообщением WM_CLOSE, которое посылает меню в трее
			}
			else
			{
				Системное_Окно::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в DestroyWindow()";

				Исключение.GetLastError = Фреймворк::GetLastError();

				Исключение.Параметры_Указатели[0] = Системное_Окно::Описатель;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}
		}




		Системное_Окно::Описатель =
		null;




		Результат =
		Фреймворк::UnregisterClassW
		(
			Коммуникация::EasyType::Имя_Оконного_Класса,
			EasyType::Описатель_Экземпляра
		);

		if (!Результат)
		{
			Системное_Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в UnregisterClassW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Коммуникация::EasyType::Имя_Оконного_Класса;

			Исключение.Параметры_Указатели[0] = EasyType::Описатель_Экземпляра;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		Создано =
		false;
	}




	proc
	Отправить_Сообщение_WM_CLOSE()
	{
		readonly
		Фреймворк::HWND
		Локальный_Описатель =
		Системное_Окно::Описатель;




		if (Локальный_Описатель == null)
		{
			return;
		}




		readonly
		Фреймворк::LRESULT
		Результат =
		Фреймворк::SendMessageW
		(
			Локальный_Описатель,		// [in] HWND   hWnd
			WM_CLOSE,					// [in] UINT   Msg
			0,							// [in] WPARAM wParam
			0							// [in] LPARAM lParam
		);




		// WM_CLOSE - If an application processes this message, it should return zero

		if (Результат != 0)
		{
			Системное_Окно::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в SendMessageW(WM_CLOSE)";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Указатели[0] = Локальный_Описатель;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}
}
