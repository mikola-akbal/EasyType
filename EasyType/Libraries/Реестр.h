#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Реестр
/// </summary>
namespace
Реестр
{
	/// <summary>
	/// Исключение Реестра
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Реестр::Исключение";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если не найден ключ или значение
	/// </summary>
	class
	Не_Найдено : public Реестр::Исключение
	{
		public:
		Не_Найдено() : Реестр::Исключение()
		{
			Имя_Типа = L"Реестр::Не_Найдено";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если ключ не найден
	/// </summary>
	class
	Ключ_Не_Найден : public Реестр::Не_Найдено
	{
		public:
		Ключ_Не_Найден() : Реестр::Не_Найдено()
		{
			Имя_Типа = L"Реестр::Ключ_Не_Найден";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если значение не найдено
	/// </summary>
	class
	Значение_Не_Найдено : public Реестр::Не_Найдено
	{
		public:
		Значение_Не_Найдено() : Реестр::Не_Найдено()
		{
			Имя_Типа = L"Реестр::Значение_Не_Найдено";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае несоответствия типа данных значения
	/// </summary>
	class
	Несоответствие_Типа_Данных : public Реестр::Исключение
	{
		public:
		Несоответствие_Типа_Данных() : Реестр::Исключение()
		{
			Имя_Типа = L"Реестр::Несоответствие_Типа_Данных";
		}
	};




	/// <summary>
	/// Корень Реестра
	/// </summary>
	namespace
	Корень
	{
		/// <summary>
		/// Корень реестра ClassesRoot
		/// </summary>
		readonly
		uint8
		Classes_Root =
		0;




		/// <summary>
		/// Корень реестра CurrentUser
		/// </summary>
		readonly
		uint8
		Current_User =
		1;




		/// <summary>
		/// Корень реестра LocalMachine
		/// </summary>
		readonly
		uint8
		Local_Machine =
		2;




		/// <summary>
		/// Корень реестра Users
		/// </summary>
		readonly
		uint8
		Users =
		3;




		/// <summary>
		/// Корень реестра CurrentConfig
		/// </summary>
		readonly
		uint8
		Current_Config =
		5;
	}




	uint32
	Прочитать_DWORD
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения
	);




	proc
	Записать_DWORD
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения,
		readonly uint32 Значение
	);
}
