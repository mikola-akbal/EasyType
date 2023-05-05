#pragma once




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
	namespace EasyType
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
		/// Порт коммуникации с EasyType
		/// </summary>
		/// 
		/// <remarks>
		/// Похоже, что порты с номерами 221...224 не используются
		/// </remarks>
		readonly
		uint16
		Порт =
		222;




		/// <summary>
		/// Сообщение, направленное EasyType-у: "Изменилась раскладка клавиатуры"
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




			/// <summary>
			/// Текущая раскладка клавиатуры потока
			/// </summary>
			public:
			uint32
			Раскладка_Клавиатуры;




			/// <summary>
			/// Битность процесса
			/// </summary>
			public:
			uint8
			Битность;
		};
	}




	/// <summary>
	/// Коммуникация с хук-контроллером
	/// </summary>
	namespace Хук_Контроллер
	{
		/// <summary>
		/// Команда от EasyType-а хук-контроллеру: "Установить хуки"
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
		/// Команда от EasyType-а хук-контроллеру: "Убрать хуки"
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
		/// Команда от EasyType-а хук-контроллеру: "Завершить работу"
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
		/// Ответ хук-контроллера EasyType-у: "Успех"
		/// </summary>
		class
		Успех : public Коммуникация::Сообщение
		{
			public:
			Успех()
			{
				// {54B9F9A0-4BE2-4ACC-8B2C-3441BE22B020}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0x54B9F9A04BE24ACC;

				*((uint64 *)Id + 1) = 0x8B2C3441BE22B020;
			}
		};




		/// <summary>
		/// Ответ хук-контроллера EasyType-у: "Неудача"
		/// </summary>
		class
		Неудача : public Коммуникация::Сообщение
		{
			public:
			Неудача()
			{
				// {45818780-3C81-4600-BFE2-EF0D477FB4EA}
				// 
				// Соответствие формату Guid в этой задаче не имеет значения

				*((uint64 *)Id + 0) = 0x458187803C814600;

				*((uint64 *)Id + 1) = 0xBFE2EF0D477FB4EA;
			}
		};




		/// <summary>
		/// Коммуникация с 32-битным хук-контроллером
		/// </summary>
		namespace _32
		{
			/// <summary>
			/// Имя оконного класса системного окна 32-битного хук-контроллера
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_Оконного_Класса =
			L"Hook.Controller.32.CB2CD06E8EBB483BA105CDDF172B5A32";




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
			/// Имя оконного класса системного окна 64-битного хук-контроллера
			/// </summary>
			readonly
			uni_16_le *
			readonly
			Имя_Оконного_Класса =
			L"Hook.Controller.64.9C9A63F636E54685887172BEC782F064";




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
