#pragma once




#include "..\EasyType.exe\Libraries\Generic.h"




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
		/// Имя События, которое определяет сообщение "Изменилась раскладка клавиатуры"
		/// </summary>
		readonly
		uni_16_le *
		readonly
		Имя_События_Изменилась_Раскладка_Клавиатуры =
		L"Local\\EasyType.Keyboard.Layout.Changed.4444BBBCB63D4FCF980CC96DF4794A5A";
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




			/// <summary>
			/// Имя События, которое определяет команду "Установить хуки для 64-битных процессов"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Установить_Хуки =
			L"Local\\EasyType.Set.Hooks.64.9BD5EA8B7B6A40FBAC91C717C76CABBE";




			/// <summary>
			/// Имя События, которое определяет команду "Убрать хуки для 64-битных процессов"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Убрать_Хуки =
			L"Local\\EasyType.Unhook.Hooks.64.9A7F0426C3AC45E2BE26C19AF123B5BA";




			/// <summary>
			/// Имя События, которое определяет команду "Завершить работу 64-битного хук-контроллера"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Завершить_Работу =
			L"Local\\EasyType.Shutdown.64.4B176DE4D0394BE99BA7D1B2FD648455";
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




			/// <summary>
			/// Имя События, которое определяет команду "Установить хуки для 32-битных процессов"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Установить_Хуки =
			L"Local\\EasyType.Set.Hooks.32.8640DA79D1A6456AAD07F1F4584E5B0A";




			/// <summary>
			/// Имя События, которое определяет команду "Убрать хуки для 32-битных процессов"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Убрать_Хуки =
			L"Local\\EasyType.Unhook.Hooks.32.12AF383DCE25434596B13B28ECD65DE8";




			/// <summary>
			/// Имя События, которое определяет команду "Завершить работу 32-битного хук-контроллера"
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_События_Завершить_Работу =
			L"Local\\EasyType.Shutdown.32.C72B9B852BCA421DBC44847A3853D1BA";
		}
	}
}
