#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// SHA2-256
/// </summary>
namespace Sha256
{
	/// <summary>
	/// Исключение Sha256
	/// </summary>
	class Исключение_Sha256 : public Исключение
	{
		public: Исключение_Sha256() : Исключение()
		{
			Имя_Типа = L"Исключение_Sha256";
		}
	};




	/// <summary>
	/// Вычисляет хэш SHA2-256 указанного сообщения.
	/// 
	/// В случае ошибки выбрасывает Исключение_Sha256.
	/// </summary>
	/// 
	/// <param name="Сообщение">Сообщение, хэш которого вычисляется</param>
	/// <param name="Длина">Длина Сообщения в байтах</param>
	/// <param name="Хэш">Буфер, принимающий 32 байта хэша</param>
	proc
	Вычислить_Хэш
	(
		readonly byte * readonly Сообщение,
		readonly uint32 Длина,
		byte * readonly Хэш
	);
}
