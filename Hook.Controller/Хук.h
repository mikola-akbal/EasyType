#pragma once




#include "Libraries\Generic.h"
#include "Libraries\Исключение.h"




/// <summary>
/// Хук
/// </summary>
namespace
Хук
{
	/// <summary>
	/// Исключение хука
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Хук::Исключение";
		}
	};




	/// <summary>
	/// Устанавливает хук.
	/// 
	/// В случае ошибки выбрасывает Исключение.
	/// </summary>
	proc
	Установить();




	/// <summary>
	/// Убирает хук.
	/// 
	/// В случае ошибки выбрасывает Исключение.
	/// </summary>
	proc
	Убрать();
}
