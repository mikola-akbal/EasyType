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
	/// Длина Id в коммуникационных сообщениях в байтах
	/// </summary>
	readonly
	uint
	Длина_Id = 16;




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
	/// Коммуникация с EasyType.exe
	/// </summary>
	namespace
	EasyType_Exe
	{
		/// <summary>
		/// Имя оконного класса системного окна EasyType
		/// </summary>
		readonly
		uni_16_le *
		readonly
		Имя_Оконного_Класса =
		L"EasyType.exe.EAA37DFE85B344BC8E35834635235179";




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
		/// Сообщение, направленное EasyType.exe: "Изменилась раскладка клавиатуры"
		/// </summary>
		class
		Изменилась_Раскладка_Клавиатуры
		{
			public:
			Изменилась_Раскладка_Клавиатуры()
			{

			}




			/// <summary>
			/// 
			/// </summary>
			/// 
			/// <remarks>
			/// {504F2E17-1038-4516-890E-D0E9224802AA}
			/// </remarks>
			public:
			readonly
			byte
			Id[Длина_Id] = { 0x50, 0x4F, 0x2E, 0x17, 0x10, 0x38, 0x45, 0x16, 0x89, 0x0E, 0xD0, 0xE9, 0x22, 0x48, 0x02, 0xAA };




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
	namespace
	Хук_Контроллер
	{
		/// <summary>
		/// Команда от EasyType.exe хук-контроллеру: "Установить хуки"
		/// </summary>
		/// 
		/// <remarks>
		/// {5C8C41C1-E808-46D2-A3E4-FFE07B33E654}
		/// </remarks>
		readonly
		byte
		Установить_Хуки[Длина_Id] = { 0x5C, 0x8C, 0x41, 0xC1, 0xE8, 0x08, 0x46, 0xD2, 0xA3, 0xE4, 0xFF, 0xE0, 0x7B, 0x33, 0xE6, 0x54 };




		/// <summary>
		/// Команда от EasyType.exe хук-контроллеру: "Убрать хуки"
		/// </summary>
		/// 
		/// <remarks>
		/// {E9F20ACE-C8D1-4BD1-BE8D-FFF2287A4B32}
		/// </remarks>
		readonly
		byte
		Убрать_Хуки[Длина_Id] = { 0xE9, 0xF2, 0x0A, 0xCE, 0xC8, 0xD1, 0x4B, 0xD1, 0xBE, 0x8D, 0xFF, 0xF2, 0x28, 0x7A, 0x4B, 0x32 };




		/// <summary>
		/// Команда от EasyType.exe хук-контроллеру: "Завершить работу"
		/// </summary>
		/// 
		/// <remarks>
		/// {8AEEEEBB-AE70-4E52-856B-CAE93A81D9A4}
		/// </remarks>
		readonly
		byte
		Завершить_Работу[Длина_Id] = { 0x8A, 0xEE, 0xEE, 0xBB, 0xAE, 0x70, 0x4E, 0x52, 0x85, 0x6B, 0xCA, 0xE9, 0x3A, 0x81, 0xD9, 0xA4 };




		/// <summary>
		/// Ответ хук-контроллера EasyType.exe: "Успех"
		/// </summary>
		/// 
		/// <remarks>
		/// {54B9F9A0-4BE2-4ACC-8B2C-3441BE22B020}
		/// </remarks>
		readonly
		byte
		Успех[Длина_Id] = { 0x54, 0xB9, 0xF9, 0xA0, 0x4B, 0xE2, 0x4A, 0xCC, 0x8B, 0x2C, 0x34, 0x41, 0xBE, 0x22, 0xB0, 0x20 };




		/// <summary>
		/// Ответ хук-контроллера EasyType.exe: "Неудача"
		/// </summary>
		/// 
		/// <remarks>
		/// {45818780-3C81-4600-BFE2-EF0D477FB4EA}
		/// </remarks>
		readonly
		byte
		Неудача[Длина_Id] = { 0x45, 0x81, 0x87, 0x80, 0x3C, 0x81, 0x46, 0x00, 0xBF, 0xE2, 0xEF, 0x0D, 0x47, 0x7F, 0xB4, 0xEA };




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
