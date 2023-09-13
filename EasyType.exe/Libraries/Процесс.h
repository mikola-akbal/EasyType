#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Процесс
/// </summary>
namespace
Процесс
{
	/// <summary>
	/// Исключение Процесса
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Процесс::Исключение";
		}
	};




	/// <summary>
	/// Создаёт процесс с указанным путём и аргументами.
	/// 
	/// В случае ошибки выбрасывает Исключение Процесса.
	/// </summary>
	/// 
	/// <param name="Путь">Путь исполнимого файла процесса</param>
	/// 
	/// <param name="Аргументы">
	/// Аргументы.
	/// Могут быть равны null.
	/// </param>
	proc
	Создать
	(
		readonly uni_16_le * readonly Путь,
		readonly uni_16_le * readonly Аргументы = null
	);




	/// <summary>
	/// Возвращает Id текущего процесса
	/// </summary>
	uint32
	Id_Текущего();
}
