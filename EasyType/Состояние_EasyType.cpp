#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\mutex.h"

#include "Иконка_В_Трее.h"
#include "Хук_Контроллеры.h"




namespace Состояние_EasyType
{
	/// <summary>
	/// Флаг, показывающий инициализирован ли модуль Состояние EasyType
	/// </summary>
	static bool Инициализировано = false;




	/// <summary>
	/// Мьютекс для исполнения метода Обновить() только одним потоком
	/// </summary>
	static mutex_handle Мьютекс = null;




	bool Инициализировать()
	{
		if (Инициализировано == true)
		{
			return true;
		}




		Мьютекс = mutex_create();

		if (Мьютекс == null)
		{
			error(L"Состояние_EasyType::Инициализировать() - error in mutex_create()");

			return false;
		}




		Инициализировано = true;

		return true;
	}




	proc Освободить()
	{
		if (Инициализировано == false)
		{
			return;
		}




		if (!mutex_close(Мьютекс))
		{
			error(L"Состояние_EasyType::Инициализировать() - error in mutex_close(Мьютекс)");
		}

		Мьютекс = null;




		Инициализировано = false;
	}




	/// <summary>
	/// Устанавливает иконку в трее в соответствии с текущей раскладкой указанного потока
	/// </summary>
	static
	proc
	Установить_Иконку_В_Трее(DWORD Id_Потока_Ввода)
	{
		HKL Раскладка_Клавиатуры = GetKeyboardLayout(Id_Потока_Ввода);

		/* В документации по GetKeyboardLayout() ошибки в исполнении этой функции не указаны.
		*  Похоже, что последняя ошибка не устанавливается.
		*/
		if (Раскладка_Клавиатуры == 0)
		{
			error_last();

			error(L"Состояние_EasyType::Установить_Иконку_В_Трее() - ошибка в GetKeyboardLayout()");

			return;
		}




		Иконка_В_Трее::Установить(Раскладка_Клавиатуры);
	}




	/// <summary>
	/// Последний Id Потока Ввода
	/// </summary>
	static
	DWORD
	Последний_Id_Потока_Ввода = 0;




	/// <summary>
	/// Устанавливает битность хуков в соответствии с битностью указанного потока
	/// </summary>
	static
	proc
	Установить_Битность_Хуков(DWORD Id_Потока_Ввода)
	{
		HANDLE Описатель_Потока = null;

		HANDLE Описатель_Процесса = null;




		do
		{
			/* Если это тот же самый поток, что и перед этим,
			 * то нет смысла открывать процесс и выяснять его разрядность -
			 * битность хуков та же
			*/
			if (Id_Потока_Ввода == Последний_Id_Потока_Ввода)
			{
				break;
			}




			Описатель_Потока = OpenThread
			(
				THREAD_QUERY_LIMITED_INFORMATION,	// [in] DWORD dwDesiredAccess
				FALSE,								// [in] BOOL  bInheritHandle
				Id_Потока_Ввода						// [in] DWORD dwThreadId
			);

			if (Описатель_Потока == null)
			{
				/*

					Периодически (примерно раз в три минуты) возникает следующая ошибка:

					GetLastError() = 87
					error_message = The parameter is incorrect.

					Это ошибка ERROR_INVALID_PARAMETER.

					Возникает при попытке открыть несуществующий поток (попробовал открывать).
					Возникает при закрытии EasyType (скорее всего, завершённый поток).

					В этом случае, наверно, ничего не делаем.
					Поток уже не существует, обновить состояние EasyType невозможно.
					Будет следующий вызов, который состояние и обновит.


				*/

				DWORD Последняя_Ошибка = GetLastError();

				if (Последняя_Ошибка == ERROR_INVALID_PARAMETER)
				{
					break;
				}




				/*

					Возникает такая ошибка:

					GetLastError() = 5
					error_message = Access is denied.

					Возникает периодически. Может появлятся 30 раз за 5 секунд.
					Видимо, попытка доступа к какому-то привилегированному потоку.

					-----------------------------------------------------------------------------------

					Удалось увидеть попытку доступа к потоку процесса dwm.exe - Desktop Window Manager.
					Для доступа к этому процессу требуются административные права.

					Регистрацию этой ошибки пока отключаем.

					Может приводить к тому, что правильная битность не будет установлена для dwm.exe,
					и хуки в этом процессе не будут установлены.

				*/

				if (Последняя_Ошибка == ERROR_ACCESS_DENIED)
				{
					break;
				}




				error_last();

				error_uint64(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в OpenThread(). Id_Потока_Ввода = ", Id_Потока_Ввода);

				break;
			}




			DWORD Id_Процесса = GetProcessIdOfThread
			(
				Описатель_Потока	// [in] HANDLE Thread
			);

			if (Id_Процесса == 0)
			{
				error_last();

				error(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в GetProcessIdOfThread()");

				break;
			}




			Описатель_Процесса = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, Id_Процесса);

			if (Описатель_Процесса == null)
			{
				// Закомментировано для проверки исправят ли проблему права доступа PROCESS_QUERY_LIMITED_INFORMATION
				// Прежде было PROCESS_QUERY_INFORMATION
				// 
				// Этой ошибки, вроде бы, больше не видно

				//DWORD Последняя_Ошибка = GetLastError();

				///* Иногда возникает эта ошибка
				// * Видимо, доступ к каким-то системным процессам
				// * Не записываем
				//*/
				//if (Последняя_Ошибка == ERROR_ACCESS_DENIED) {
				//	break;
				//}




				error_last();

				error(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в OpenProcess()");

				break;
			}




			/* Wow64 - Это 32-битный процесс, запущенный на 64-битной платформе
			*/

			BOOL Процесс_Wow_64;

			if (!IsWow64Process(Описатель_Процесса, &Процесс_Wow_64))
			{
				error_last();

				error(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в IsWow64Process()");

				break;
			}




			if (Процесс_Wow_64)
			{
				Хук_Контроллеры::Установить_Битность(32);
			}
			else
			{
				Хук_Контроллеры::Установить_Битность(64);
			}




			Последний_Id_Потока_Ввода = Id_Потока_Ввода;

		} while (false);




		if (Описатель_Потока != null)
		{
			if (!CloseHandle(Описатель_Потока))
			{
				error_last();

				error(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в CloseHandle(Описатель_Потока)");
			}
		}

		if (Описатель_Процесса != null)
		{
			if (!CloseHandle(Описатель_Процесса))
			{
				error_last();

				error(L"Состояние_EasyType::Установить_Битность_Хуков() - ошибка в CloseHandle(Описатель_Процесса)");
			}
		}
	}




	proc
	Обновить(DWORD Id_Потока_Ввода)
	{
		mutex_acquire_result Результат = mutex_acquire
		(
			Мьютекс,		// mutex_handle mutex
			5 * 1000		// const uint32 timeout - миллисекунды
		);

		if (Результат == mutex_acquire_error)
		{
			error(L"Состояние_EasyType::Обновить() - ошибка в mutex_acquire()");

			return;
		}

		if (Результат == mutex_acquire_timeout)
		{
			error(L"Состояние_EasyType::Обновить() - таймаут mutex_acquire()");

			return;
		}

		// mutex_acquire_success




		Установить_Иконку_В_Трее(Id_Потока_Ввода);

		Установить_Битность_Хуков(Id_Потока_Ввода);

		mutex_release(Мьютекс);
	}
}
