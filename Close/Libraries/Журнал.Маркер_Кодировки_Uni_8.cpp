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




#include "Журнал.h"
#include "Файл.h"




namespace
Журнал
{
	namespace
	Маркер_Кодировки_Uni_8
	{
		/// <summary>
		/// Тело маркера кодировки Uni_8
		/// </summary>
		readonly
		static
		byte
		Тело[3] =
		{ 0xEF, 0xBB, 0xBF };




		/// <summary>
		/// Записывает в начало файла маркер кодировки UTF-8
		/// </summary>
		proc
		Записать(readonly ::Файл::Описатель Описатель)
		{
			Файл::Установить_Позицию
			(
				Описатель,								// readonly Файл::Описатель Описатель
				Файл::Отсчёт_Смещения::От_Начала,		// readonly uint32 Отсчёт_Смещения
				0										// readonly int64 Смещение
			);




			Файл::Записать
			(
				Описатель,			// readonly Файл::Описатель Описатель
				Тело,				// readonly byte * readonly Буфер
				length(Тело)		// readonly uint Длина
			);
		}




		proc
		Записать_Если_Файл_Слишком_Мал_Чтобы_Содержать_Маркер(readonly ::Файл::Описатель Описатель)
		{
			bool
			Записать =
			false;




			try
			{
				readonly
				uint64
				Длина_Файла =
				Файл::Получить_Длину(Описатель);




				if (Длина_Файла < length(Тело))
				{
					Записать =
					true;
				}
			}
			catch (readonly Файл::Не_Существует &)
			{
				Записать =
				true;
			}




			if (Записать == true)
			{
				Маркер_Кодировки_Uni_8::Записать(Описатель);
			}
		}
	}
}
