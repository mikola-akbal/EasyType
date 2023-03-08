#pragma once

#include "generic.h"

/* WinNT.h: typedef PVOID HANDLE; */
typedef generic * mutex_handle;




/// <summary>
/// Создаёт безымянный мьютекс Windows.
/// В случае ошибки возвращает null.
/// </summary>
mutex_handle mutex_create(bool initial_owner = false, bool executing_of_error = false);




/// <summary>
/// Закрывает мьютекс
/// </summary>
bool mutex_close(mutex_handle mutex, bool executing_of_error = false);




#if !defined(infinite)
	/* WinBase.h: #define INFINITE 0xFFFFFFFF */
	#define infinite (0xFFFFFFFF)
#endif




/// <summary>
/// Занимает мьютекс.
/// timeout - таймаут в миллисекундах или infinite.
/// Возвращает bool - удалось ли занять мьютекс.
/// </summary>
bool mutex_acquire(mutex_handle mutex, const uint32 timeout = infinite, bool executing_of_error = false);




/// <summary>
/// Освобождает мьютекс
/// </summary>
bool mutex_release(mutex_handle mutex, bool executing_of_error = false);
