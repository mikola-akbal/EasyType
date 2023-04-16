#pragma once

#include "generic.h"

/// <summary>
/// Вычисляет хэш SHA2-256 указанного сообщения
/// </summary>
/// 
/// <param name="Сообщение">Сообщение, хэш которого вычисляется</param>
/// <param name="Длина">Длина Сообщения в байтах</param>
/// <param name="Хэш">Буфер, принимающий 32 байта хэша</param>
proc sha256_hash(byte * Сообщение, const uint32 Длина, byte * Хэш);
