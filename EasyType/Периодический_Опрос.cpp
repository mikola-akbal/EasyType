//#include "units\threads.h"
//#include "units\errors.h"
//#include "units\events.h"
//
//#include "Обновление_Индикации.h"
//
//
//
//
//static event_handle Описатель_События = null;
//
//static thread_handle Описатель_Потока = null;
//
//static bool Выход = false;
//
//
//
//
//static uint32 Процедура_Потока(generic * argument) {
//	while (true) {
//		if (Выход) {
//			return 0;
//		}
//
//		Обновить_Индикацию();
//
//		if (!event_wait(Описатель_События, 250)) {
//			error("Периодический_Опрос.Процедура_Потока() - error in event_wait()");
//
//			thread_sleep(50);
//		}
//	}
//}
//
//
//
//
//bool Периодический_Опрос_Запустить() {
//	if (!Описатель_События) {
//		Описатель_События = event_create();
//
//		if (!Описатель_События) {
//			return false;
//		}
//	}
//
//
//
//
//	if (!Описатель_Потока) {
//		Описатель_Потока = thread_create(Процедура_Потока);
//
//		if (!Описатель_Потока) {
//			return false;
//		}
//	}
//
//
//
//
//	Выход = false;
//
//
//
//
//	return true;
//}
//
//
//
//
//proc Периодический_Опрос_Остановить() {
//	Выход = true;
//
//	if (Описатель_События) {
//		if (!event_set(Описатель_События)) {
//			error("Периодический_Опрос_Остановить() - error in event_set()");
//		}
//	}
//
//	if (Описатель_Потока) {
//		if (!thread_wait(Описатель_Потока)) {
//			error("Периодический_Опрос_Остановить() - error in thread_wait()");
//		}
//	}
//
//	if (Описатель_Потока) {
//		if (!thread_release(Описатель_Потока)) {
//			error("Периодический_Опрос_Остановить() - error in thread_release()");
//		}
//
//		Описатель_Потока = null;
//	}
//
//	if (Описатель_События) {
//		if (!event_release(Описатель_События)) {
//			error("Периодический_Опрос_Остановить() - error in event_release()");
//		}
//
//		Описатель_События = null;
//	}
//}
