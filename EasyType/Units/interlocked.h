#pragma once

#include "generic.h"




/// <summary>
/// Interlocked инкремент переменной int32.
/// Возвращает результат инкремента.
/// </summary>
int32 interlocked_increment_int32(int32 * variable);




/// <summary>
/// Interlocked декремент переменной int32.
/// Возвращает результат декремента.
/// </summary>
int32 interlocked_decrement_int32(int32 * variable);




/// <summary>
/// Interlocked добавление к переменной int32.
/// Возвращает результат добавления.
/// </summary>
int32 interlocked_add_int32(int32 * variable, const int32 value);
