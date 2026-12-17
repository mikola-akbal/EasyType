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
	Исключение_Хука : public Исключение
	{
		public: Исключение_Хука() : Исключение()
		{
			Имя_Типа = L"Исключение_Хука";
		}
	};




	/// <summary>
	/// Устанавливает хук.
	/// 
	/// В случае ошибки выбрасывает Исключение_Хука.
	/// </summary>
	proc
	Установить();




	/// <summary>
	/// Убирает хук.
	/// 
	/// В случае ошибки выбрасывает Исключение_Хука.
	/// </summary>
	proc
	Убрать();
}
