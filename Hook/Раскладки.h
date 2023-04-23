#pragma once




namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Units\Generic.h"




/// <summary>
/// Раскладки - файл Layouts
/// </summary>
namespace Раскладки
{
	/// <summary>
	/// Исключение раскладок
	/// </summary>
	class Исключение_Раскладок : public Исключение
	{
		public: Исключение_Раскладок() : Исключение()
		{
			Имя_Типа = L"Исключение_Раскладок";
		}
	};




	/// <summary>
	/// Раскладка
	/// </summary>
	class
	Раскладка
	{
		/// <summary>
		/// Указатель на следующую Раскладку в списке.
		/// null, если эта Раскладка последняя в списке.
		/// </summary>
		public: Раскладка * Следующая = null;




		/// <summary>
		/// Клавиша, включающая раскладку
		/// </summary>
		/// 
		/// <remarks>
		/// Код виртуальной клавиши
		/// </remarks>
		public: Framework::WPARAM Клавиша = 0;




		/// <summary>
		/// Id раскладки.
		/// 
		/// Например, L"00000409".
		/// </summary>
		public: uni_16_le * Id = null;




		/// <summary>
		/// Описатель загруженной раскладки
		/// </summary>
		public: Framework::HKL Описатель = null;
	};




	/// <summary>
	/// Раскладки
	/// </summary>
	/// 
	/// <remarks>
	/// Указатель на первую Раскладку в списке
	/// </remarks>
	extern Раскладка * Раскладки;




	/// <summary>
	/// Загружает раскладки из файла Layouts
	/// </summary>
	proc Загрузить();




	/// <summary>
	/// Освобождает ресурсы, используемые Раскладками
	/// </summary>
	proc Освободить();
}
