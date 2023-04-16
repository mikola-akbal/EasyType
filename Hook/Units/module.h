#pragma once

#include "generic.h"




/// <summary>
/// Модуль
/// </summary>
/// 
/// <remarks>
/// Данные об исполнимом модуле, в котором находится код
/// </remarks>
class module
{
	/// <summary>
	/// Полный путь
	/// </summary>
	public: wchar_t * path;




	/// <summary>
	/// Папка, содержащая модуль, со слэшем на конце
	/// </summary>
	public: wchar_t * folder;




	/// <summary>
	/// Имя файла
	/// </summary>
	public: wchar_t * name;




	/// <summary>
	/// Расширение файла вместе с точкой
	/// </summary>
	public: wchar_t * extension;




	/// <summary>
	/// Имя файла без расширения
	/// </summary>
	public: wchar_t * name_without_extension;
};




/// <summary>
/// Возвращает module.
/// В случае ошибки возвращает null.
/// </summary>
/// 
/// <remarks>
/// Создаёт экземпляр класса module и сохраняет указатель на него в статической переменной.
/// При последующих вызовах возвращает ранее сохранённый экземпляр.
/// 
/// Освобождение этого экземпляра не предусмотрено, поскольку усложняет использование.
/// Освобождение происходит при закрытии процесса.
/// </remarks>
module * module_get(bool executing_of_error = false);
