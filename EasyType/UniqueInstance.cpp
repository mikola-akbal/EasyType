#include "framework.h"

#include "..\..\units\errors\errors.h"

/* Обеспечение запуска только одного экземпляра приложения
 * Для каждого приложения указывай уникальное имя мьютекса
*/
static const wchar_t * MutexName = L"Global0422CAF20EA74969BA8997DEA182E60E";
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
