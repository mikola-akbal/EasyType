#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Процесс
/// </summary>
namespace Процесс
{
	/// <summary>
	/// Исключение процесса
	/// </summary>
	class Исключение_Процесса : public Исключение
	{
		public: Исключение_Процесса() : Исключение()
		{
			Имя_Типа = L"Исключение_Процесса";
		}
	};




	/// <summary>
	/// Создаёт процесс с указанным путём и аргументами.
	/// 
	/// В случае ошибки выбрасывает Исключение_Процесса.
	/// </summary>
	/// 
	/// <param name="Путь">Путь исполнимого файла процесса</param>
	/// 
	/// <param name="Аргументы">
	/// Аргументы.
	/// Могут быть равны null.
	/// </param>
	proc Создать(readonly uni_16_le * readonly Путь, readonly uni_16_le * readonly Аргументы = null);
}
