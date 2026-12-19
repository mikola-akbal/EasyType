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




	/// <summary>
	/// Описатель Окна
	/// </summary>
	/// 
	/// <remarks>
	/// winnt.h (Windows SDK):
	/// 
	/// typedef void * HANDLE;
	/// 
	/// windef.h:
	/// 
	/// typedef HANDLE HWND;
	/// </remarks>
	typedef
	generic *
	Описатель;




	proc
	Установить_Положение
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y
	);

	proc
	Установить_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);

	proc
	Установить_Положение_И_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);




	proc
	Установить_Большую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	);




	proc
	Установить_Маленькую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	);




	proc
	Поместить_В_Центре_Экрана(readonly Окно::Описатель Описатель);




	Окно::Описатель
	Создать
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly uni_16_le * Имя_Класса,
		readonly uni_16_le * Текст,
		readonly uint32 Стиль
	);




	Окно::Описатель
	Создать_Static
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * Текст
	);




	Окно::Описатель
	Создать_Button
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * Текст,
		readonly uint16 Id
	);




	Окно::Описатель
	Создать_Progress
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель
	);




	proc
	Получить_Прямоугольник_Экрана(Фреймворк::RECT * readonly Прямоугольник);




	proc
	Получить_Прямоугольник_Клиентской_Области
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	proc
	Получить_Прямоугольник
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	bool
	Получить_Нормальное_Положение
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	proc
	Установить_Стандартный_Шрифт(readonly Окно::Описатель Описатель);




	proc
	Показать
	(
		readonly Окно::Описатель Описатель,
		readonly int show
	);




	bool
	Закрыть(readonly Окно::Описатель Описатель);




	/// <summary>
	/// Combo_Box
	/// </summary>
	namespace
	Combo_Box
	{
		bool
		Очистить(readonly Окно::Описатель Combo_Box);




		proc
		Добавить
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * readonly Строка,
			readonly uint32 Значение
		);




		uint32
		Получить_Количество(readonly Окно::Описатель Combo_Box);




		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			uint * readonly Значение
		);




		proc
		Установить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			readonly uint32 Значение
		);




		proc
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		proc
		Установить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * readonly Строка
		);




		/* (-1) if no item selected */
		int32
		Получить_Текущий_Индекс(readonly Окно::Описатель Combo_Box);




		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель Combo_Box,
			readonly int32 Индекс
		);




		proc
		Удалить_Значение
		(
			readonly Окно::Описатель Combo_Box,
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
		Очистить(readonly Окно::Описатель List_Box);




		/// <summary>
		/// Добавляет в List_Box новый элемент
		/// </summary>
		proc
		Добавить
		(
			readonly Окно::Описатель List_Box,
			readonly uni_16_le * Строка,
			readonly uint32 Значение
		);




		proc
		Удалить_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly uint32 Индекс
		);




		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель List_Box,
			uint * readonly Значение
		);




		bool
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель List_Box,
			uni_16_le * Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		uint
		Получить_Количество(readonly Окно::Описатель List_Box);




		/* (-1) if no item selected */
		int32
		Получить_Текущий_Индекс(readonly Окно::Описатель List_Box);




		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly int32 Индекс
		);
	}




	/* String is null-terminated */
	proc
	Получить_Текст
	(
		readonly Окно::Описатель Описатель,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	);

	proc
	Установить_Текст
	(
		readonly Окно::Описатель Описатель,
		readonly uni_16_le * readonly Строка
	);




	proc
	Enable
	(
		readonly Окно::Описатель Описатель,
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
			readonly Окно::Описатель Edit,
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
			readonly Окно::Описатель Описатель_Диалога,
			int Id,
			readonly uni_16_le * Строка
		);
	}
}
