#pragma once




namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"
#include "Исключение.h"
#include "Файл.h"
#include "Строка.h"
#include "Семафор.h"




/// <summary>
/// Журнал
/// </summary>
/// 
/// <remarks>
/// Все интерфейсные функции Журнала должны съедать все исключения
/// </remarks>
class
Журнал
{
	//************************************************************************************************************
	//********* Интерфейсные *************************************************************************************
	//************************************************************************************************************




	/// <summary>
	/// Записывает в Журнал информацию об Исключении
	/// </summary>
	public:
	static
	proc
	Запись_Исключение(readonly::Исключение * readonly Исключение);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	public:
	static
	proc
	Запись(readonly ascii7 * readonly Строка);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2,
		readonly ascii7 * readonly Строка_3
	);




	/// <summary>
	/// Записывает в Журнал строку
	/// </summary>
	public:
	static
	proc
	Запись(readonly uni_16_le * readonly Строка);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1
	);



	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uni_16_le * readonly Строка_3,
		readonly uni_16_le * readonly Строка_4,
		readonly uni_16_le * readonly Строка_5
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию указанных строк
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_Uni_16_Le,
		readonly ascii7 * readonly Строка_Ascii_7
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления числа
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly ascii7 * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления числа
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичного представления числа
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly ascii7 * readonly Строка_0,
		readonly uint64 Число,
		readonly ascii7 * readonly Строка_1,
		readonly ascii7 * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичных представлений чисел
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uint64 Число_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и десятичных представлений чисел
	/// </summary>
	public:
	static
	proc
	Запись
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число_0,
		readonly uni_16_le * readonly Строка_1,
		readonly uint64 Число_1,
		readonly uni_16_le * readonly Строка_2,
		readonly uint64 Число_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления указателя
	/// </summary>
	public:
	static
	proc
	Запись_Указатель
	(
		readonly uni_16_le * readonly Строка,
		readonly generic * readonly Указатель
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк, десятичного представления числа и шестнадцатеричного представления указателя
	/// </summary>
	public:
	static
	proc
	Запись_Число_Указатель
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly generic * readonly Указатель
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления числа
	/// </summary>
	public:
	static
	proc
	Запись_Шестнадцатеричное
	(
		readonly ascii7 * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и шестнадцатеричного представления числа
	/// </summary>
	public:
	static
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка,
		readonly uint64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и шестнадцатеричного представления числа
	/// </summary>
	public:
	static
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строк и шестнадцатеричного представления числа
	/// </summary>
	public:
	static
	proc
	Запись_Шестнадцатеричное
	(
		readonly uni_16_le * readonly Строка_0,
		readonly uint64 Число,
		readonly uni_16_le * readonly Строка_1,
		readonly uni_16_le * readonly Строка_2
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и десятичного представления вещественного числа
	/// </summary>
	public:
	static
	proc
	Запись_Вещественное
	(
		readonly ascii7 * readonly Строка,
		readonly real64 Число
	);




	/// <summary>
	/// Записывает в Журнал конкатенацию строки и содержимого памяти в шестнадцатеричном виде
	/// </summary>
	public:
	static
	proc
	Запись_Память
	(
		readonly uni_16_le * readonly Строка,
		readonly byte * readonly Память,
		readonly uint Длина
	);




	/// <summary>
	/// Записывает в Журнал информацию об ошибке errno
	/// </summary>
	public:
	static
	proc
	Запись_Errno(readonly int Errno);




	/// <summary>
	/// Записывает в Журнал информацию об ошибке errno
	/// </summary>
	public:
	static
	proc
	Запись_Errno();




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке Windows
	/// </summary>
	public:
	static
	proc
	Запись_GetLastError(readonly uint32 GetLastError);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке Windows
	/// </summary>
	public:
	static
	proc
	Запись_GetLastError();




	/// <summary>
	/// Записывает в Журнал код и описание ошибки
	/// </summary>
	public:
	static
	proc
	Запись_Код_И_Описание_Ошибки(readonly uint32 Код_Ошибки);




	/// <summary>
	/// Записывает в Журнал описание ошибки
	/// </summary>
	public:
	static
	proc
	Запись_Описание_Ошибки(readonly uint32 Код_Ошибки);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке WSA
	/// </summary>
	public:
	static
	proc
	Запись_WSAGetLastError(readonly int32 WSAGetLastError);




	/// <summary>
	/// Записывает в Журнал информацию о последней ошибке WSA
	/// </summary>
	public:
	static
	proc
	Запись_WSAGetLastError();




	/// <summary>
	/// Записывает в Журнал информацию об ошибке общего диалога
	/// </summary>
	public:
	static
	proc
	Запись_CommDlgExtendedError();




	/// <summary>
	/// Записывает в Журнал информацию об оконном сообщении
	/// </summary>
	public:
	static
	proc
	Запись_Оконное_Сообщение
	(
		readonly Фреймворк::HWND Описатель_Окна,
		readonly Фреймворк::UINT Сообщение,
		readonly Фреймворк::WPARAM wParam,
		readonly Фреймворк::LPARAM lParam
	);




	//************************************************************************************************************
	//********* Внутренние ***************************************************************************************
	//************************************************************************************************************




	/// <summary>
	/// Исключение Журнала
	/// </summary>
	/// 
	/// <remarks>
	/// Для внутреннего использования.
	/// Не выходит за пределы Журнала.
	/// </remarks>
	private:
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Журнал::Исключение";
		}
	};




	/// <summary>
	/// Максимальная длина файла журнала в байтах
	/// </summary>
	private:
	static
	readonly
	uint64
	Максимальная_Длина_Файла;;




	/// <summary>
	/// Маркер кодировки UTF-8
	/// </summary>
	private:
	class
	Маркер_Кодировки_Uni_8
	{
		/// <summary>
		/// Записывает в начало файла маркер кодировки UTF-8
		/// </summary>
		public:
		static
		proc
		Записать(readonly Файл::Описатель Описатель);




		/// <summary>
		/// Записывает в начало файла маркер кодировки UTF-8
		/// </summary>
		public:
		static
		proc
		Записать(readonly uni_16_le * readonly Путь_Файла);




		public:
		static
		proc
		Если_Файл_Пустой_Записать(readonly uni_16_le * readonly Путь_Файла);
	};




	/// <summary>
	/// Старые записи
	/// </summary>
	private:
	class
	Старые_Записи
	{
		/// <summary>
		/// Находит и возвращает указатель на первый байт символа UTF-8.
		/// 
		/// Начинает с начала буфера и проходит до его конца.
		/// 
		/// Возвращаемый указатель находится в пределах буфера.
		/// 
		/// Если первый байт символа UTF-8 не найден, выбрасывает Исключение Журнала.
		/// </summary>
		public:
		static
		readonly
		byte *
		Найти_Границу_Символа_Uni_8
		(
			readonly byte * readonly Буфер_Uni_8,
			readonly uint Длина_В_Байтах
		);




		/// <summary>
		/// Удаляет старые записи
		/// </summary>
		public:
		static
		proc
		Удалить(readonly uni_16_le * readonly Путь_Файла);




		/// <summary>
		/// Если файл журнала стал слишком большой, удаляет старые записи
		/// </summary>
		public:
		static
		proc
		Если_Файл_Слишком_Большой_Удалить(readonly uni_16_le * readonly Путь_Файла);
	};




	/// <summary>
	/// Формирует и возвращает путь файла журнала.
	/// 
	/// Этот буфер нужно освободить.
	/// </summary>
	/// 
	/// <returns>
	/// Указатель, который гарантированно не равен null
	/// </returns>
	private:
	static
	uni_16_le *
	Сформировать_Путь_Файла();




	/// <summary>
	/// Строка
	/// </summary>
	private:
	class
	Строка
	{
		/// <summary>
		/// Кодировка строки
		/// </summary>
		public:
		readonly
		uint8
		Кодировка;




		/// <summary>
		/// Указатель на строку в указанной кодировке
		/// </summary>
		public:
		readonly
		generic *
		readonly
		Указатель;
	};




	/// <summary>
	/// Строки
	/// </summary>
	private:
	class
	Строки
	{
		/// <summary>
		/// Количество строк
		/// </summary>
		public:
		readonly
		uint
		Количество;




		/// <summary>
		/// Указатель на массив строк
		/// </summary>
		public:
		readonly
		Журнал::Строка *
		readonly
		Указатель_На_Массив_Строк;
	};




	private:
	static
	proc
	Записать_Префикс_С_Временем_Id_Процесса_И_Id_Потока(readonly Файл::Описатель Описатель);




	private:
	static
	proc
	Записать_Строку_Ascii_7
	(
		readonly Файл::Описатель Описатель,
		readonly ascii7 * readonly Строка_Ascii_7
	);




	private:
	static
	proc
	Записать_Строку_Uni_16_Le
	(
		readonly Файл::Описатель Описатель,
		readonly uni_16_le * readonly Строка_Uni_16_Le
	);




	private:
	static
	proc
	Записать_Строку
	(
		readonly Файл::Описатель Описатель,
		readonly Журнал::Строка * readonly Строка
	);




	private:
	static
	proc
	Запись_При_Занятом_Семафоре(readonly Журнал::Строки * readonly Строки);




	private:
	class
	Исполнение_Только_Одним_Потоком
	{
		/// <summary>
		/// Замок создания Семафора
		/// </summary>
		private:
		static
		byte
		Замок_Создания_Семафора;




		/// <summary>
		/// Семафор, обеспечивающий исполнение только одним потоком
		/// </summary>
		public:
		static
		::Семафор::Описатель
		Описатель_Семафора;




		/// <summary>
		/// Возвращает символ ASCII, соответствующий значению шестнадцатеричной цифры.
		/// Значение должно быть в пределах 0 ... 15.
		/// </summary>
		private:
		static
		ascii7
		Значение_Шестнадцатеричной_Цифры_В_Символ_ASCII(readonly byte Значение);




		/// <summary>
		/// Формирует и возвращает имя Семафора.
		/// Этот буфер нужно освободить.
		/// </summary>
		private:
		static
		uni_16_le *
		Сформировать_Имя_Семафора();




		/// <summary>
		/// Создаёт Семафор с именем, соответствующим пути файла процесса
		/// </summary>
		private:
		static
		::Семафор::Описатель
		Создать_Семафор();




		/// <summary>
		/// Создаёт Семафор, если он ещё не создан
		/// </summary>
		public:
		static
		proc
		Создать_Семафор_Если_Он_Ещё_Не_Создан();
	};




	/// <summary>
	/// Главная функция, делающая запись.
	/// 
	/// Все остальные функции записывают путём вызова этой функции.
	/// 
	/// Занимает Семафор, обеспечивающий запись в файл журнала только одним потоком.
	/// </summary>
	/// 
	/// <param name="Строки">
	/// Строки, конкатенацию которых нужно записать в Журнал
	/// </param>
	private:
	static
	proc
	Запись(readonly Журнал::Строки * readonly Строки);




	private:
	static
	proc
	Запись_Описание_Ошибки
	(
		readonly uint32 Код_Ошибки,
		readonly uint16 Id_Языка
	);




	private:
	static
	proc
	Запись_Мнемоника_Ошибки(readonly uint32 Код_Ошибки);
};
