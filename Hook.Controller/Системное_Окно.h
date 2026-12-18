#pragma once




#include "Libraries\Generic.h"




/// <summary>
/// Системное окно
/// </summary>
namespace
Системное_Окно
{
	/// <summary>
	/// Исключение системного окна
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Системное_Окно::Исключение";
		}
	};




	/// <summary>
	/// Создаёт системное окно
	/// </summary>
	proc
	Создать();




	/// <summary>
	/// Закрывает системное окно
	/// </summary>
	proc
	Закрыть();




	/// <summary>
	/// Отправляет системному окну сообщение WM_CLOSE
	/// </summary>
	proc
	Отправить_Сообщение_WM_CLOSE();
}
