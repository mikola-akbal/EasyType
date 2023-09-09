namespace
Фреймворк
{
	#ifndef Ntddk_H

		#define Ntddk_H

		#include <ntddk.h>

	#endif
}




#include "Семафор.h"




namespace
Семафор
{
	proc
	Инициализировать(Тело * readonly Семафор)
	{
		Фреймворк::KeInitializeSemaphore
		(
			Семафор,	// [out] PRKSEMAPHORE Semaphore
			1,			// [in]  LONG         Count        -    Начальное число свободных "путей" Семафора
			1			// [in]  LONG         Limit        -    Максимальное число "путей" Семафора
		);
	}




	//bool
	//Занять(Тело * readonly Семафор)
	//{
	//	Фреймворк::NTSTATUS
	//	Результат =
	//	Фреймворк::KeWaitForSingleObject
	//	(
	//		Семафор,								// PVOID Object
	//		Фреймворк::KWAIT_REASON::Executive,		// KWAIT_REASON WaitReason
	//		Фреймворк::MODE::KernelMode,			// KPROCESSOR_MODE WaitMode
	//		FALSE,									// BOOLEAN Alertable
	//		NULL									// PLARGE_INTEGER Timeout
	//	);




	//	//Фреймворк::RaiseException();

	//	//__try
	//	//{

	//	//}
	//	//__except(EXCEPTION_EXECUTE_HANDLER) {
	//	//		/* Error handling code */
	//	//		...
	//	//	}
	//}
}
