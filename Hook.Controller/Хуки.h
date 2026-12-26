#pragma once




#include "Libraries\Generic.h"
#include "Libraries\Исключение.h"




/// <summary>
/// Хуки
/// </summary>
namespace
Хуки
{
	/// <summary>
	/// Исключение хуков
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Хуки::Исключение";
		}
	};




	/// <summary>
	/// Устанавливает хуки.
	/// 
	/// В случае ошибки выбрасывает Исключение.
	/// </summary>
	proc
	Установить();




	/// <summary>
	/// Убирает хуки.
	/// 
	/// В случае ошибки выбрасывает Исключение.
	/// </summary>
	proc
	Убрать();
}
