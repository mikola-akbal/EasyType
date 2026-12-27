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




	/// <summary>
	/// Возвращает описатель окна переднего плана (foreground window).
	/// Значение может быть равно null - например, когда окно теряет активность.
	/// </summary>
	/// <returns></returns>
	Окно::Описатель
	Найти_Окно_Переднего_Плана();




	/// <summary>
	/// Устанавливает положение окна
	/// </summary>
	proc
	Установить_Положение
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y
	);




	/// <summary>
	/// Устанавливает размер окна
	/// </summary>
	proc
	Установить_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);




	/// <summary>
	/// Устанавливает положение и размер окна
	/// </summary>
	proc
	Установить_Положение_И_Размер
	(
		readonly Окно::Описатель Описатель,
		readonly uint32 x,
		readonly uint32 y,
		readonly uint32 Ширина,
		readonly uint32 Высота
	);




	/// <summary>
	/// Устанавливает большую иконку окна
	/// </summary>
	proc
	Установить_Большую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	);




	/// <summary>
	/// Устанавливает маленькую иконку окна
	/// </summary>
	proc
	Установить_Маленькую_Иконку
	(
		readonly Окно::Описатель Описатель,
		readonly Фреймворк::HICON Иконка
	);




	/// <summary>
	/// Помещает окно в центре экрана
	/// </summary>
	proc
	Поместить_В_Центре_Экрана(readonly Окно::Описатель Описатель);




	/// <summary>
	/// Создаёт окно
	/// </summary>
	/// 
	/// <returns>
	/// Описатель окна, который гарантированно не равен null
	/// </returns>
	Окно::Описатель
	Создать
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly uni_16_le * Имя_Класса,
		readonly uni_16_le * Текст,
		readonly uint32 Стиль
	);




	/// <summary>
	/// Создаёт Static
	/// </summary>
	/// 
	/// <returns>
	/// Описатель Static, который гарантированно не равен null
	/// </returns>
	Окно::Описатель
	Создать_Static
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * readonly Текст
	);




	/// <summary>
	/// Создаёт Button
	/// </summary>
	/// 
	/// <returns>
	/// Описатель Button, который гарантированно не равен null
	/// </returns>
	Окно::Описатель
	Создать_Button
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель,
		readonly uni_16_le * readonly Текст,
		readonly uint16 Id
	);




	/// <summary>
	/// Создаёт Progress
	/// </summary>
	/// 
	/// <returns>
	/// Описатель Progress, который гарантированно не равен null
	/// </returns>
	Окно::Описатель
	Создать_Progress
	(
		readonly Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения,
		readonly Окно::Описатель Родитель
	);




	/// <summary>
	/// Получает прямоугольник экрана
	/// </summary>
	proc
	Получить_Прямоугольник_Экрана(Фреймворк::RECT * readonly Прямоугольник);




	/// <summary>
	/// Получает прямоугольник клиентской области
	/// </summary>
	proc
	Получить_Прямоугольник_Клиентской_Области
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	/// <summary>
	/// Получает прямоугольник окна
	/// </summary>
	proc
	Получить_Прямоугольник
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	/// <summary>
	/// Получает нормальное положение окна
	/// </summary>
	bool
	Получить_Нормальное_Положение
	(
		readonly Окно::Описатель Описатель,
		Фреймворк::RECT * readonly Прямоугольник
	);




	/// <summary>
	/// Устанавливает стандартный шрифт для окна и всех его детей
	/// </summary>
	proc
	Установить_Стандартный_Шрифт(readonly Окно::Описатель Описатель);




	/// <summary>
	/// Показывает окно
	/// </summary>
	proc
	Показать
	(
		readonly Окно::Описатель Описатель,
		readonly int show
	);




	/// <summary>
	/// Закрывает окно
	/// </summary>
	bool
	Закрыть(readonly Окно::Описатель Описатель);




	/// <summary>
	/// Combo_Box
	/// </summary>
	namespace
	Combo_Box
	{
		/// <summary>
		/// Очищает Combo_Box
		/// </summary>
		bool
		Очистить(readonly Окно::Описатель Combo_Box);




		/// <summary>
		/// Добавляет в Combo_Box новый элемент
		/// </summary>
		proc
		Добавить
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * readonly Строка,
			readonly uint32 Значение
		);




		/// <summary>
		/// Получает количество элементов в Combo_Box
		/// </summary>
		/// 
		/// <returns>
		/// Количество элементов в Combo_Box
		/// </returns>
		uint32
		Получить_Количество(readonly Окно::Описатель Combo_Box);




		/// <summary>
		/// Получает текущее значение, выбранное в Combo_Box
		/// </summary>
		/// 
		/// <returns>
		/// true - если элемент в Combo_Box выбран.
		/// false - если элемент в Combo_Box не выбран.
		/// </returns>
		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			uint * readonly Значение
		);




		/// <summary>
		/// Устанавливает текущее значение в Combo_Box
		/// </summary>
		proc
		Установить_Текущее_Значение
		(
			readonly Окно::Описатель Combo_Box,
			readonly uint32 Значение
		);




		/// <summary>
		/// Получает текущую строку в Combo_Box
		/// </summary>
		proc
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		/// <summary>
		/// Устанавливает текущую строку в Combo_Box
		/// </summary>
		proc
		Установить_Текущую_Строку
		(
			readonly Окно::Описатель Combo_Box,
			readonly uni_16_le * readonly Строка
		);




		/// <summary>
		/// Получает текущий индекс в Combo_Box
		/// </summary>
		/// 
		/// <returns>
		/// Текущий индекс или -1 если нет выбранного элемента
		/// </returns>
		int32
		Получить_Текущий_Индекс(readonly Окно::Описатель Combo_Box);




		/// <summary>
		/// Устанавливает текущий индекс в Combo_Box
		/// </summary>
		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель Combo_Box,
			readonly int32 Индекс
		);




		/// <summary>
		/// Удаляет значение из Combo_Box
		/// </summary>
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
			readonly uni_16_le * readonly Строка,
			readonly uint32 Значение
		);




		/// <summary>
		/// Удаляет из List_Box элемент с указанным индексом
		/// </summary>
		proc
		Удалить_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly uint32 Индекс
		);




		/// <summary>
		/// Получает значение текущего элемента List_Box
		/// </summary>
		/// 
		/// <returns>
		/// true - элемент в List_Box выбран.
		/// false - элемент в List_Box не выбран.
		/// </returns>
		bool
		Получить_Текущее_Значение
		(
			readonly Окно::Описатель List_Box,
			uint * readonly Значение
		);




		/// <summary>
		/// Получает текущую строку в List_Box
		/// </summary>
		/// 
		/// <returns>
		/// true - если элемент в List_Box выбран.
		/// false - если элемент в List_Box не выбран.
		/// </returns>
		bool
		Получить_Текущую_Строку
		(
			readonly Окно::Описатель List_Box,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		);




		/// <summary>
		/// Получает количество элементов в List_Box
		/// </summary>
		uint
		Получить_Количество(readonly Окно::Описатель List_Box);




		/// <summary>
		/// Получает текущий индекс в List_Box
		/// </summary>
		/// 
		/// <returns>
		/// Индекс выбранного элемента в List_Box или -1 если элемент не выбран.
		/// </returns>
		int32
		Получить_Текущий_Индекс(readonly Окно::Описатель List_Box);




		/// <summary>
		/// Устанавливает текущий индекс в List_Box
		/// </summary>
		proc
		Установить_Текущий_Индекс
		(
			readonly Окно::Описатель List_Box,
			readonly int32 Индекс
		);
	}




	/// <summary>
	/// Получает текст окна.
	/// Возвращает Буфер со строкой, завершённой null.
	/// </summary>
	proc
	Получить_Текст
	(
		readonly Окно::Описатель Описатель,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	);




	/// <summary>
	/// Устанавливает текст окна
	/// </summary>
	proc
	Установить_Текст
	(
		readonly Окно::Описатель Описатель,
		readonly uni_16_le * readonly Строка
	);




	/// <summary>
	/// Активирует или деактивирует окно
	/// </summary>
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
		/// <summary>
		/// Устанавливает максимальную длину текста
		/// </summary>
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
		/// <summary>
		/// Устанавливает текст элемента диалога
		/// </summary>
		proc
		Установить_Текст_Элемента
		(
			readonly Окно::Описатель Описатель_Диалога,
			readonly int Id,
			readonly uni_16_le * readonly Строка
		);
	}
}
