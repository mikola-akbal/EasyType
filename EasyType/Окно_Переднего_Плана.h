#pragma once




#include "Libraries\Generic.h"




/// <summary>
/// Окно переднего плана (foreground window)
/// </summary>
namespace
Окно_Переднего_Плана
{
	/// <summary>
	/// Исключение окна переднего плана (foreground window)
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Окно_Переднего_Плана::Исключение";
		}
	};




	/// <summary>
	/// Обновляет состояние EasyType (хуки, иконка) в соответствии с текущим окном переднего плана (foreground window)
	/// </summary>
	proc
	Обновить_Состояние_EasyType();
}
