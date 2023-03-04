#include "units\threads.h"
#include "units\errors.h"
#include "units\events.h"

#include "Окно_Переднего_Плана.h"




namespace Периодический_Опрос
{
	/// <summary>
	/// Опрашивающий поток
	/// </summary>
	namespace Поток
	{
		/// <summary>
		/// Описатель потока
		/// </summary>
		static thread_handle Описатель = null;




		/// <summary>
		/// Флаг выхода из потока
		/// </summary>
		static bool Флаг_Выхода = false;




		/// <summary>
		/// Событие выхода из потока
		/// </summary>
		static event_handle Событие_Выхода = null;




		/// <summary>
		/// Процедура потока
		/// </summary>
		static uint32 Процедура(generic *)
		{
			while (true)
			{
				if (Флаг_Выхода)
				{
					break;
				}




				Окно_Переднего_Плана::Обновить_Состояние_EasyType();




				// Итерация через каждые 100 мс.
				// Должно хватить.
				// Задержка во внедрении перехватчиков и в отображении флага
				// будет не больше десятой доли секунды.

				if (event_wait(Событие_Выхода, 100) == false)
				{
					error(L"Периодический_Опрос::Поток::Процедура() - error in event_wait()");

					thread_sleep(25);
				}
			}




			return 0;
		}
	}




	static bool Запущен = false;




	bool Запустить()
	{
		if (Запущен == true)
		{
			return true;
		}




		Поток::Событие_Выхода = event_create();

		if (Поток::Событие_Выхода == null)
		{
			error(L"Периодический_Опрос::Запустить() - error in event_create()");

			return false;
		}




		Поток::Флаг_Выхода = false;




		Поток::Описатель = thread_create(Поток::Процедура);

		if (Поток::Описатель == null)
		{
			error(L"Периодический_Опрос::Запустить() - error in thread_create()");

			return false;
		}




		Запущен = true;

		return true;
	}




	proc Остановить()
	{
		if (Запущен == false)
		{
			return;
		}




		Поток::Флаг_Выхода = true;




		if (event_set(Поток::Событие_Выхода) == false)
		{
			error(L"Периодический_Опрос::Остановить() - error in event_set()");
		}




		if (thread_wait(Поток::Описатель) == false)
		{
			error(L"Периодический_Опрос::Остановить() - error in thread_wait()");
		}




		if (thread_release(Поток::Описатель) == false)
		{
			error(L"Периодический_Опрос::Остановить() - error in thread_release()");
		}

		Поток::Описатель = null;




		if (event_close(Поток::Событие_Выхода) == false)
		{
			error(L"Периодический_Опрос::Остановить() - error in event_close()");
		}

		Поток::Событие_Выхода = null;




		Запущен = false;
	}
}
