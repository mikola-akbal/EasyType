#include "framework.h"

#include "..\..\units\errors\errors.h"

/* Обеспечение запуска только одного экземпляра приложения
 * Для каждого приложения указывай уникальное имя мьютекса
*/
#if defined(_WIN64)
	#define MutexName (L"Global049C5476AB7C4551A9DBBA83009581CD")
#else
	#define MutexName (L"Global8519493A6F3844109CE35BFF0C7DE92E")
#endif

static HANDLE Mutex = null;
static bool Acquired = false;

bool UniqueInstanceAcquireMutex() {
	Mutex = CreateMutex(NULL, FALSE, MutexName);
	if (Mutex == null) {
		error_last();
		error("UniqueInstanceAcquireMutex() - error in CreateMutex()");
		return false;
	}

	// Без ожидания
	DWORD WaitResult = WaitForSingleObject(Mutex, 0);

	if (WaitResult == WAIT_TIMEOUT) {
		error(L"UniqueInstanceAcquireMutex() - приложение уже запущено");
		return false;
	}

	if (WaitResult != WAIT_OBJECT_0) {
		error_last();
		error("UniqueInstanceAcquireMutex() - error in WaitForSingleObject(Mutex)");
		return false;
	}

	Acquired = true;

	return true;
}

void UniqueInstanceRelease() {
	if (Acquired) {
		if (!ReleaseMutex(Mutex)) {
			error_last();
			error("UniqueInstanceRelease() - error in ReleaseMutex(Mutex)");
		}

		Acquired = false;
	}

	if (Mutex) {
		CloseHandle(Mutex);
		Mutex = null;
	}
}
