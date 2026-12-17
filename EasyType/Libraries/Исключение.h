#pragma once




#include "Generic.h"




/// <summary>
/// Исключение
/// </summary>
class
Исключение
{
	/// <summary>
	/// Имя типа
	/// </summary>
	/// 
	/// <remarks>
	/// Задействовать оператор typeid не удалось из-за конфликта заголовочных файлов
	/// </remarks>
	public:
	readonly
	uni_16_le *
	Имя_Типа =
	null;




	/// <summary>
	/// Сообщение
	/// </summary>
	public:
	readonly
	uni_16_le *
	Сообщение =
	null;




	/// <summary>
	/// Параметры-указатели
	/// </summary>
	public:
	readonly
	generic *
	Параметры_Указатели[8]
	{ null, null, null, null, null, null, null, null };




	/// <summary>
	/// Параметры uint
	/// </summary>
	public:
	uint
	Параметры_Uint[8]
	{ 0, 0, 0, 0, 0, 0, 0, 0 };




	/// <summary>
	/// Параметры uint64
	/// </summary>
	public:
	uint64
	Параметры_Uint64[8]
	{ 0, 0, 0, 0, 0, 0, 0, 0 };




	/// <summary>
	/// Параметры uni_16_le
	/// </summary>
	public:
	readonly
	uni_16_le *
	Параметры_Uni_16_Le[8]
	{ null, null, null, null, null, null, null, null };




	/// <summary>
	/// Параметры ascii7
	/// </summary>
	public:
	readonly
	ascii7 *
	Параметры_Ascii_7[8]
	{ null, null, null, null, null, null, null, null };




	/// <summary>
	/// Значение, возвращённое функцией GetLastError()
	/// </summary>
	public:
	uint32
	GetLastError =
	0;




	/// <summary>
	/// Значение errno
	/// </summary>
	public:
	int32
	Errno =
	0;




	/// <summary>
	/// Значение, возвращённое функцией WSAGetLastError()
	/// </summary>
	public:
	int32
	WSAGetLastError =
	0;




	/// <summary>
	/// Значение кода ошибки
	/// </summary>
	public:
	uint32
	Код_Ошибки =
	0;




	/// <summary>
	/// Файл
	/// </summary>
	public:
	readonly
	uni_16_le *
	Файл =
	null;




	/// <summary>
	/// Номер строки
	/// </summary>
	public:
	uint32
	Номер_Строки =
	0;




	public:
	Исключение();
};
