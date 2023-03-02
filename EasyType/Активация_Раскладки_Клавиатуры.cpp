#include "framework.h"

#include "units\generic.h"
#include "units\errors.h"

#include "Иконка_В_Трее.h"




DWORD Последний_Id_Потока = 0;




proc
Активация_Раскладки_Клавиатуры_Инициализировать()
{
	// Мьютекс
}




proc
Активирована_Раскладка_Клавиатуры(DWORD Id_Потока)
{
	HKL Раскладка_Клавиатуры = GetKeyboardLayout(Id_Потока);

	if (Раскладка_Клавиатуры == 0)
	{
		error_last();

		error(L"Активирована_Раскладка_Клавиатуры() - ошибка в GetKeyboardLayout()");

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
