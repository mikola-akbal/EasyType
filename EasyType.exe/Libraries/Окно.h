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




	proc Установить_Положение(Фреймворк::HWND window, readonly uint32 x, readonly uint32 y);

	proc Установить_Размер(Фреймворк::HWND window, readonly uint32 width, readonly uint32 height);

	proc Установить_Положение_И_Размер(Фреймворк::HWND window, readonly uint32 x, readonly uint32 y, readonly uint32 width, readonly uint32 height);

	proc Поместить_В_Центре_Экрана(Фреймворк::HWND window);




	Фреймворк::HWND Создать_Окно(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly uni_16_le * class_name, readonly uni_16_le * text, uint32 style);

	Фреймворк::HWND Создать_Static(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent, readonly uni_16_le * text);

	Фреймворк::HWND Создать_Button(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent, readonly uni_16_le * text, readonly uint16 id);

	Фреймворк::HWND Создать_Progress(Фреймворк::HINSTANCE Описатель_Экземпляра_Приложения, readonly Фреймворк::HWND parent);




	proc get_screen_rectangle(Фреймворк::RECT * rectangle);

	proc get_client_rectangle(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle);

	proc get_window_rectangle(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle);

	bool get_window_normal_placement(readonly Фреймворк::HWND window, Фреймворк::RECT * rectangle);




	proc Установить_Стандартный_Шрифт(Фреймворк::HWND window);

	proc window_show(Фреймворк::HWND window, int show);




	bool Закрыть(Фреймворк::HWND window);




	bool combo_box_clear(Фреймворк::HWND combo_box);

	proc combo_box_add(Фреймворк::HWND combo_box, readonly uni_16_le * string, readonly uint32 value);

	uint32 combo_box_count(Фреймворк::HWND combo_box);

	bool combo_box_get_current_value(Фреймворк::HWND combo_box, uint32 * value);

	proc combo_box_set_current_value(Фреймворк::HWND combo_box, readonly uint32 value);

	proc combo_box_get_current_string(Фреймворк::HWND combo_box, uni_16_le * string, readonly uint string_buffer_length);

	proc combo_box_set_current_string(Фреймворк::HWND combo_box, readonly uni_16_le * string);

	/* (-1) if no item selected */
	int32 combo_box_get_current_index(Фреймворк::HWND combo_box);

	proc combo_box_set_current_index(Фреймворк::HWND combo_box, readonly int32 index);

	proc combo_box_remove_value(Фреймворк::HWND combo_box, readonly uint32 value);




	proc list_box_clear(Фреймворк::HWND list_box);

	proc list_box_add(Фреймворк::HWND list_box, readonly uni_16_le * string, readonly uint32 value);

	proc list_box_remove_index(Фреймворк::HWND list_box, readonly uint32 index);

	bool list_box_get_current_value(Фреймворк::HWND list_box, uint32 * value);

	bool list_box_get_current_string(Фреймворк::HWND list_box, uni_16_le * string, readonly uint string_buffer_length);

	uint32 list_box_count(Фреймворк::HWND list_box);

	/* (-1) if no item selected */
	int32 list_box_get_current_index(Фреймворк::HWND list_box);

	proc list_box_set_current_index(Фреймворк::HWND list_box, readonly int32 index);




	/* String is null-terminated */
	proc Получить_Текст(readonly Фреймворк::HWND window, uni_16_le * readonly buffer, readonly uint buffer_length);

	proc Установить_Текст(readonly Фреймворк::HWND window, readonly uni_16_le * readonly string);




	proc window_enable(Фреймворк::HWND window, readonly bool Состояние);




	proc edit_set_text_limit(Фреймворк::HWND edit, readonly uint32 limit);




	proc Установить_Текст_Элемента_Диалога(Фреймворк::HWND Описатель_Диалога, int id, readonly uni_16_le * string);
}




/// <summary>
/// Журнал
/// </summary>
/// 
/// <remarks>
/// Все интерфейсные функции Журнала должны съедать все исключения
/// </remarks>
namespace Журнал
{
	/// <summary>
	/// Записывает в Журнал информацию об оконном сообщении
	/// </summary>
	proc
	Запись_Оконное_Сообщение
	(
		readonly Фреймворк::HWND Описатель_Окна,
		readonly Фреймворк::UINT Сообщение,
		readonly Фреймворк::WPARAM wParam,
		readonly Фреймворк::LPARAM lParam
	);
}
