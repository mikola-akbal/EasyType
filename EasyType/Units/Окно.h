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




#include "Generic.h"
#include "Исключение.h"




namespace Окно
{
	/// <summary>
	/// Исключение окна
	/// </summary>
	class Исключение_Окна : public Исключение
	{
		public: Исключение_Окна() : Исключение()
		{
			Имя_Типа = L"Исключение_Окна";
		}
	};




	proc Установить_Положение(Framework::HWND window, readonly uint32 x, readonly uint32 y);

	proc Установить_Размер(Framework::HWND window, readonly uint32 width, readonly uint32 height);

	proc Установить_Положение_И_Размер(Framework::HWND window, readonly uint32 x, readonly uint32 y, readonly uint32 width, readonly uint32 height);

	proc Поместить_В_Центре_Экрана(Framework::HWND window);




	Framework::HWND Создать_Окно(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly uni_16_le * class_name, readonly uni_16_le * text, uint32 style);

	Framework::HWND Создать_Static(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent, readonly uni_16_le * text);

	Framework::HWND Создать_Button(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent, readonly uni_16_le * text, readonly uint16 id);

	Framework::HWND Создать_Progress(Framework::HINSTANCE Описатель_Экземпляра_Приложения, readonly Framework::HWND parent);




	proc get_screen_rectangle(Framework::RECT * rectangle);

	proc get_client_rectangle(readonly Framework::HWND window, Framework::RECT * rectangle);

	proc get_window_rectangle(readonly Framework::HWND window, Framework::RECT * rectangle);

	bool get_window_normal_placement(readonly Framework::HWND window, Framework::RECT * rectangle);




	proc Установить_Стандартный_Шрифт(Framework::HWND window);

	proc window_show(Framework::HWND window, int show);




	bool Закрыть(Framework::HWND window);




	bool combo_box_clear(Framework::HWND combo_box);

	proc combo_box_add(Framework::HWND combo_box, readonly uni_16_le * string, readonly uint32 value);

	uint32 combo_box_count(Framework::HWND combo_box);

	bool combo_box_get_current_value(Framework::HWND combo_box, uint32 * value);

	proc combo_box_set_current_value(Framework::HWND combo_box, readonly uint32 value);

	proc combo_box_get_current_string(Framework::HWND combo_box, uni_16_le * string, readonly uint string_buffer_length);

	proc combo_box_set_current_string(Framework::HWND combo_box, readonly uni_16_le * string);

	/* (-1) if no item selected */
	int32 combo_box_get_current_index(Framework::HWND combo_box);

	proc combo_box_set_current_index(Framework::HWND combo_box, readonly int32 index);

	proc combo_box_remove_value(Framework::HWND combo_box, readonly uint32 value);




	proc list_box_clear(Framework::HWND list_box);

	proc list_box_add(Framework::HWND list_box, readonly uni_16_le * string, readonly uint32 value);

	proc list_box_remove_index(Framework::HWND list_box, readonly uint32 index);

	bool list_box_get_current_value(Framework::HWND list_box, uint32 * value);

	bool list_box_get_current_string(Framework::HWND list_box, uni_16_le * string, readonly uint string_buffer_length);

	uint32 list_box_count(Framework::HWND list_box);

	/* (-1) if no item selected */
	int32 list_box_get_current_index(Framework::HWND list_box);

	proc list_box_set_current_index(Framework::HWND list_box, readonly int32 index);




	/* String is null-terminated */
	proc Получить_Текст(readonly Framework::HWND window, uni_16_le * readonly buffer, readonly uint buffer_length);

	proc Установить_Текст(readonly Framework::HWND window, readonly uni_16_le * readonly string);




	proc window_enable(Framework::HWND window, readonly bool Состояние);




	proc edit_set_text_limit(Framework::HWND edit, readonly uint32 limit);




	proc Установить_Текст_Элемента_Диалога(Framework::HWND Описатель_Диалога, int id, readonly uni_16_le * string);
}




namespace Журнал
{
	/// <summary>
	/// Возвращает мнемонику оконного сообщения.
	/// 
	/// Например, L"WM_COPY".
	/// 
	/// Возвращает null, если код сообщения неизвестен.
	/// </summary>
	/// 
	/// <returns>
	/// Указатель на неизменяемую строку или null
	/// </returns>
	readonly
	uni_16_le *
	Мнемоника_Оконного_Сообщения(readonly Framework::UINT Сообщение);




	/// <summary>
	/// Формирует в буфере описание wParam, если оно доступно.
	/// 
	/// В любом случае, финализирует строку в буфере нулевым символом.
	/// </summary>
	proc
	Сформировать_Описание_wParam
	(
		readonly Framework::UINT Сообщение,
		readonly Framework::WPARAM wParam,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	);




	/// <summary>
	/// Формирует в буфере описание lParam, если оно доступно.
	/// 
	/// В любом случае, финализирует строку в буфере нулевым символом.
	/// </summary>
	proc
	Сформировать_Описание_lParam
	(
		readonly Framework::UINT Сообщение,
		readonly Framework::LPARAM lParam,
		uni_16_le * readonly Буфер,
		readonly uint Длина_Буфера_В_Символах
	);




	/// <summary>
	/// Записывает в Журнал информацию об оконном сообщении
	/// </summary>
	proc
	Запись_Оконного_Сообщения
	(
		readonly Framework::HWND Описатель_Окна,
		readonly Framework::UINT Сообщение,
		readonly Framework::WPARAM wParam,
		readonly Framework::LPARAM lParam
	);
}
