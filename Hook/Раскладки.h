#pragma once

#include "framework.h"

#include "units\generic.h"




namespace Раскладки
{
	/// <summary>
	/// Раскладка
	/// </summary>
	class
	Раскладка
	{
		/// <summary>
		/// Клавиша, включающая раскладку
		/// </summary>
		/// 
		/// <remarks>
		/// Код виртуальной клавиши
		/// </remarks>
		const WPARAM Клавиша = 0;




		/// <summary>
		/// Id раскладки.
		/// 
		/// Например, L"00000409".
		/// </summary>
		const wchar_t * Id = null;




		/// <summary>
		/// Описатель загруженной раскладки
		/// </summary>
		const HKL Описатель = null;
	};




	/// <summary>
	/// Загружает раскладки из файла Layouts
	/// </summary>
	proc Загрузить();
}
