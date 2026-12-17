#pragma once




#include "..\EasyType\Libraries\Generic.h"




/// <summary>
/// Коммуникация
/// </summary>
/// 
/// <remarks>
/// Коммуникация между частями решения EasyType
/// </remarks>
namespace
Коммуникация
{
	/// <summary>
	/// Коммуникация с EasyType
	/// </summary>
	namespace
	EasyType
	{
		/// <summary>
		/// Имя оконного класса системного окна EasyType
		/// </summary>
		readonly
		uni_16_le *
		readonly
		Имя_Оконного_Класса =
		L"EasyType.EAA37DFE85B344BC8E35834635235179";




		/// <summary>
		/// Сообщение "Изменилась раскладка клавиатуры"
		/// </summary>
		/// 
		/// <remarks>
		/// WinUser.h:
		/// 
		/// #define WM_APP 0x8000
		/// </remarks>
		readonly
		uint16
		Сообщение_Изменилась_Раскладка_Клавиатуры =
		0x8000 + 1;




		/// <summary>
		/// Сообщение из трея
		/// </summary>
		/// 
		/// <remarks>
		/// WinUser.h:
		/// 
		/// #define WM_APP 0x8000
		/// </remarks>
		readonly
		uint16
		Сообщение_Из_Трея =
		0x8000 + 2;
	}




	/// <summary>
	/// Коммуникация с хук-контроллерами
	/// </summary>
	namespace
	Хук_Контроллеры
	{
		/// <summary>
		/// Коммуникация с 64-битным хук-контроллером
		/// </summary>
		namespace
		_64
		{
			/// <summary>
			/// Имя оконного класса системного окна 64-битного хук-контроллера
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_Оконного_Класса =
			L"EasyType.Hook.Controller.64.CB2CD06E8EBB483BA105CDDF172B5A32";
		}




		/// <summary>
		/// Коммуникация с 32-битным хук-контроллером
		/// </summary>
		namespace
		_32
		{
			/// <summary>
			/// Имя оконного класса системного окна 32-битного хук-контроллера
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_Оконного_Класса =
			L"EasyType.Hook.Controller.32.81945E77F0AD4C0395D5B04CE5A6B390";
		}




		/// <summary>
		/// Сообщение, определяющее команду "Установить хуки"
		/// </summary>
		/// 
		/// <remarks>
		/// WinUser.h:
		/// 
		/// #define WM_APP 0x8000
		/// </remarks>
		readonly
		uint16
		Сообщение_Установить_Хуки =
		0x8000 + 3;




		/// <summary>
		/// Сообщение, определяющее команду "Убрать хуки"
		/// </summary>
		/// 
		/// <remarks>
		/// WinUser.h:
		/// 
		/// #define WM_APP 0x8000
		/// </remarks>
		readonly
		uint16
		Сообщение_Убрать_Хуки =
		0x8000 + 4;
	}
}
