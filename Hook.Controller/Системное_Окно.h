#pragma once




#include "Units\Generic.h"




/// <summary>
/// Системное окно
/// </summary>
namespace Системное_Окно
{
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
