#pragma once




namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Libraries\Generic.h"




/// <summary>
/// Иконка раскладки
/// </summary>
namespace
Иконка_Раскладки
{
	/// <summary>
	/// Исключение иконки раскладки
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public: Исключение() : ::Исключение()
		{
			Имя_Типа = L"Иконка_Раскладки::Исключение";
		}
	};




	/// <summary>
	/// Получает и возвращает иконку раскладки для указанного основного языка и подъязыка
	/// </summary>
	Фреймворк::HICON
	Получить
	(
		readonly uint8 Id_Основного_Языка,
		readonly uint8 Id_Подъязыка
	);




	/// <summary>
	/// Возвращает иконку неизвестной раскладки
	/// </summary>
	Фреймворк::HICON
	Неизвестная();
}
