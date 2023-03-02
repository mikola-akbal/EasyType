#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"
#include "units\mutex.h"

#include "Иконка_В_Трее.h"




namespace Активация_Раскладки
{
	/// <summary>
	/// 
	/// </summary>
	static bool Инициализирована = false;




	/// <summary>
	/// Мьютекс для исполнения обработчика только одним потоком
	/// </summary>
	static mutex_handle Мьютекс = null;




	bool Инициализировать()
	{
		if (Инициализирована == true)
		{
			return true;
		}




		Мьютекс = mutex_create();

		if (Мьютекс == null)
		{
			error(L"Активация_Раскладки::Инициализировать() - error in mutex_create()");

			return false;
		}




		Инициализирована = true;

		return true;
	}




	proc Освободить()
	{
		if (Инициализирована == false)
		{
			return;
		}




		if (!mutex_close(Мьютекс))
		{
			error(L"Активация_Раскладки::Инициализировать() - error in mutex_close(Мьютекс)");
		}

		Мьютекс = null;




		Инициализирована = false;
	}




	static DWORD Последний_Id_Потока = 0;




	proc
	Произошла(DWORD Id_Потока)
	{
		HKL Раскладка_Клавиатуры = GetKeyboardLayout(Id_Потока);

		/* В документации по GetKeyboardLayout() ошибки в исполнении этой функции не указаны.
		*  Похоже, что последняя ошибка не устанавливается.
		*/
		if (Раскладка_Клавиатуры == 0)
		{
			error_last();

			error(L"Активация_Раскладки::Произошла() - ошибка в GetKeyboardLayout()");

			return;
		}




		Иконка_В_Трее::Установить(Раскладка_Клавиатуры);




		/* Если это тот же самый поток, что и перед этим,
		 * то нет смысла открывать процесс и выяснять его разрядность -
		 * битность хуков та же
		*/
		if (Id_Потока == Последний_Id_Потока)
		{
			return;
		}




		HANDLE Описатель_Потока = OpenThread
		(
			THREAD_QUERY_LIMITED_INFORMATION,	// [in] DWORD dwDesiredAccess,
			FALSE,								// [in] BOOL  bInheritHandle,
			Id_Потока							// [in] DWORD dwThreadId
		);

		if (Описатель_Потока == null)
		{
			error_last();

			error(L"Активирована_Раскладка_Клавиатуры() - ошибка в OpenThread()");

			return;
		}





	}
}
