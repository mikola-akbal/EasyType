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




#include "..\EasyType\Units\Generic.h"




/// <summary>
/// Коммуникация
/// </summary>
/// 
/// <remarks>
/// Коммуникация между частями решения EasyType
/// </remarks>
namespace Коммуникация
{
	/// <summary>
	/// Коммуникационное сообщение
	/// </summary>
	class
	Сообщение
	{
		/// <summary>
		/// Id коммуникационного сообщения
		/// </summary>
		/// 
		/// <remarks>
		/// Guid
		/// </remarks>
		public:
		byte Id[16];
	};




	/// <summary>
	/// Адрес IPv4 коммуникации
	/// </summary>
	/// 
	/// <remarks>
	/// localhost
	/// </remarks>
	readonly
	uni_16_le *
	readonly
	Адрес =
	L"127.0.0.1";




	/// <summary>
	/// Коммуникация с EasyType
	/// </summary>
	/// 
	/// <remarks>
	/// Похоже, что порты с номерами 221...224 не используются
	/// </remarks>
	namespace EasyType
	{
		/// <summary>
		/// Порт коммуникации с EasyType
		/// </summary>
		readonly
		uint16
		Порт =
		222;




		/// <summary>
		/// Сообщение, направленное к EasyType: "Изменилась раскладка клавиатуры"
		/// </summary>
		class
		Изменилась_Раскладка_Клавиатуры : public Коммуникация::Сообщение
		{
			public:
			Изменилась_Раскладка_Клавиатуры()
			{
				// {504F2E17-1038-4516-890E-D0E9224802AA}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0x504F2E1710384516;

				*((uint64 *)Id + 1) = 0x890ED0E9224802AA;
			}




			/// <summary>
			/// Id потока, в котором изменилась раскладка клавиатуры
			/// </summary>
			public:
			uint32
			Id_Потока;
		};
	}




	/// <summary>
	/// Коммуникация с хук-контроллером
	/// </summary>
	namespace Хук_Контроллер
	{
		/// <summary>
		/// Команда хук-контроллеру: "Установить хуки"
		/// </summary>
		class
		Установить_Хуки : public Коммуникация::Сообщение
		{
			public:
			Установить_Хуки()
			{
				// {5C8C41C1-E808-46D2-A3E4-FFE07B33E654}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0x5C8C41C1E80846D2;

				*((uint64 *)Id + 1) = 0xA3E4FFE07B33E654;
			}
		};




		/// <summary>
		/// Команда хук-контроллеру: "Убрать хуки"
		/// </summary>
		class
		Убрать_Хуки : public Коммуникация::Сообщение
		{
			public:
			Убрать_Хуки()
			{
				// {E9F20ACE-C8D1-4BD1-BE8D-FFF2287A4B32}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0xE9F20ACEC8D14BD1;

				*((uint64 *)Id + 1) = 0xBE8DFFF2287A4B32;
			}
		};




		/// <summary>
		/// Команда хук-контроллеру: "Завершить работу"
		/// </summary>
		class
		Завершить_Работу : public Коммуникация::Сообщение
		{
			public:
			Завершить_Работу()
			{
				// {8AEEEEBB-AE70-4E52-856B-CAE93A81D9A4}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0x8AEEEEBBAE704E52;

				*((uint64 *)Id + 1) = 0x856BCAE93A81D9A4;
			}
		};




		/// <summary>
		/// Коммуникация с 32-битным хук-контроллером
		/// </summary>
		namespace _32
		{
			/// <summary>
			/// Порт коммуникации с 32-битным хук-контроллером
			/// </summary>
			readonly
			uint16
			Порт =
			223;
		}




		/// <summary>
		/// Коммуникация с 64-битным хук-контроллером
		/// </summary>
		namespace _64
		{
			/// <summary>
			/// Порт коммуникации с 64-битным хук-контроллером
			/// </summary>
			readonly
			uint16
			Порт =
			224;
		}
	}
}







#define Хук_Контроллер_64_Имя_Оконного_Класса (L"Hook.Controller.64.9C9A63F636E54685887172BEC782F064")

#define Хук_Контроллер_32_Имя_Оконного_Класса (L"Hook.Controller.32.CB2CD06E8EBB483BA105CDDF172B5A32")

#define EasyType_Имя_Оконного_Класса (L"EasyType.EAA37DFE85B344BC8E35834635235179")




#define WM_Сообщение_Из_Трея (WM_APP + 12)




#define WM_Команда_Хук_Контроллеру_Установить_Хуки (WM_APP + 22)

#define WM_Команда_Хук_Контроллеру_Убрать_Хуки (WM_APP + 24)




/*	LRESULT - это знаковое целое переменной длины
	На 64-битной платформе - это 64-битное целое
	На 32-битной платформе - это 32-битное целое

	----------------------------------------------

	typedef LONG_PTR LRESULT;

	#if defined(_WIN64)
		typedef __int64 LONG_PTR; 
	#else
		typedef long LONG_PTR;
	#endif

*/




#define LRESULT_Успех_Команды_Хук_Контроллера		(0x55738444)

#define LRESULT_Неудача_Команды_Хук_Контроллера		(0x7DD0F07B)




/// <summary>
/// Посылается после активации раскладки вызовом ActivateKeyboardLayout().
/// Посылается после обработки сообщения WM_INPUTLANGCHANGE оконной процедурой.
/// 
/// wParam - Id потока, в котором произошли эти события.
/// 
/// WinDef.h:
/// 
/// typedef UINT_PTR WPARAM;
/// 
/// #if defined(_WIN64)
///     typedef unsigned __int64 UINT_PTR;
/// #else
///     typedef unsigned int UINT_PTR;
/// #endif
/// </summary>
#define WM_Изменилась_Раскладка_Клавиатуры (WM_APP + 28)
