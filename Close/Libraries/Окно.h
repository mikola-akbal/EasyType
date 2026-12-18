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




namespace
Окно
{
	/// <summary>
	/// Исключение Окна
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Окно::Исключение";
		}
	};




	proc
	Установить_Положение
	(
		Фреймворк::HWND Описатель,
		readonly uint32 x,
		readonly uint32 y
	);

	proc
	Установить_Размер
	(
		Фреймворк::HWND Описатель,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);

	proc
	Установить_Положение_И_Размер
	(
		Фреймворк::HWND Описатель,
		readonly uint32 x,
		readonly uint32 y,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);




	proc
	Поместить_В_Центре_Экрана(Фреймворк::HWND Описатель);




	Фреймворк::HWND
	Создать
	(
		Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly uni_16_le * Имя_Класса,
		readonly uni_16_le * Текст,
		uint32 style
	);




	Фреймворк::HWND
	Создать_Static
	(
		Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Фреймворк::HWND Родитель,
		readonly uni_16_le * Текст
	);




	Фреймворк::HWND
	Создать_Button
	(
		Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Фреймворк::HWND Родитель,
		readonly uni_16_le * Текст,
		readonly uint16 Id
	);




	Фреймворк::HWND
	Создать_Progress
	(
		Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Фреймворк::HWND Родитель
	);




	proc
	Получить_Прямоугольник_Экрана(Фреймворк::RECT * Прямоугольник);




	proc
	Получить_Прямоугольник_Клиентской_Области
	(
		readonly Фреймворк::HWND Описатель,
		Фреймворк::RECT * Прямоугольник
	);




	proc
	Получить_Прямоугольник
	(
		readonly Фреймворк::HWND Описатель,
		Фреймворк::RECT * Прямоугольник
	);




	bool
	Получить_Нормальное_Положение
	(
		readonly Фреймворк::HWND Описатель,
		Фреймворк::RECT * Прямоугольник
	);




	proc
	Установить_Стандартный_Шрифт(Фреймворк::HWND Описатель);

	proc
	Показать
	(
		Фреймворк::HWND Описатель,
		int show
	);




	bool
	Закрыть(Фреймворк::HWND Описатель);




	/// <summary>
	/// Combo_Box
	/// </summary>
	namespace
	Combo_Box
	{
		bool
		Очистить(Фреймворк::HWND Combo_Box);




		proc
		Добавить
		(
			Фреймворк::HWND Combo_Box,
			readonly uni_16_le * Строка,
			readonly uint32 Значение
		);




		uint32
		Получить_Количество(Фреймворк::HWND Combo_Box);




		bool
		Получить_Текущее_Значение
		(
			Фреймворк::HWND Combo_Box,
			uint * Значение
		);




		proc
		Установить_Текущее_Значение
		(
			Фреймворк::HWND Combo_Box,
			readonly uint32 Значение
		);




		proc
		Получить_Текущую_Строку
		(
			Фреймворк::HWND Combo_Box,
			uni_16_le * Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		proc
		Установить_Текущую_Строку
		(
			Фреймворк::HWND Combo_Box,
			readonly uni_16_le * Строка
		);




		/* (-1) if no item selected */
		int32
		Получить_Текущий_Индекс(Фреймворк::HWND Combo_Box);




		proc
		Установить_Текущий_Индекс
		(
			Фреймворк::HWND Combo_Box,
			readonly int32 Индекс
		);




		proc
		Удалить_Значение
		(
			Фреймворк::HWND Combo_Box,
			readonly uint32 Значение
		);
	}




	/// <summary>
	/// List_Box
	/// </summary>
	namespace
	List_Box
	{
		/// <summary>
		/// Очищает List_Box
		/// </summary>
		proc
		Очистить(Фреймворк::HWND List_Box);




		/// <summary>
		/// Добавляет в List_Box новый элемент
		/// </summary>
		proc
		Добавить
		(
			Фреймворк::HWND List_Box,
			readonly uni_16_le * Строка,
			readonly uint32 Значение
		);




		proc
		Удалить_Индекс
		(
			Фреймворк::HWND List_Box,
			readonly uint32 Индекс
		);




		bool
		Получить_Текущее_Значение
		(
			Фреймворк::HWND List_Box,
			uint * Значение
		);




		bool
		Получить_Текущую_Строку
		(
			Фреймворк::HWND List_Box,
			uni_16_le * Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		uint
		Получить_Количество(Фреймворк::HWND List_Box);




		/* (-1) if no item selected */
		int32
		Получить_Текущий_Индекс(Фреймворк::HWND List_Box);




		proc
		Установить_Текущий_Индекс
		(
			Фреймворк::HWND List_Box,
			readonly int32 Индекс
		);
	}




	/* String is null-terminated */
	proc
	Получить_Текст
	(
		readonly Фреймворк::HWND Описатель,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	);

	proc
	Установить_Текст
	(
		readonly Фреймворк::HWND Описатель,
		readonly uni_16_le * readonly Строка
	);




	proc
	Enable
	(
		Фреймворк::HWND Описатель,
		readonly bool Состояние
	);




	/// <summary>
	/// Edit
	/// </summary>
	namespace
	Edit
	{
		proc
		Установить_Максимальную_Длину_Текста
		(
			Фреймворк::HWND Edit,
			readonly uint32 Максимальная_Длина_Текста
		);
	}




	/// <summary>
	/// Диалог
	/// </summary>
	namespace
	Диалог
	{
		proc
		Установить_Текст_Элемента
		(
			Фреймворк::HWND Описатель_Диалога,
			int Id,
			readonly uni_16_le * Строка
		);
	}
}
