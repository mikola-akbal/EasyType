#include <string.h>
#include <stdio.h>
#include <stdlib.h>

namespace Windows
{
	#include "targetver.h"
	#include <windows.h>
}

#include "generic.h"
#include "errors.h"
#include "memory.h"
#include "strings.h"
#include "executable.h"




// Длины буферов в символах
#define path_buffer_length (4 * 1024)
#define folder_buffer_length path_buffer_length
#define name_buffer_length (512)
#define extension_buffer_length name_buffer_length
#define name_without_extension_buffer_length name_buffer_length




static
executable *
Общий_Экземпляр = null;




executable *
executable_get(bool executing_of_error)
{
	if (Общий_Экземпляр != null)
	{
		return Общий_Экземпляр;
	}




	executable * Экземпляр = null;

	bool Результат = false;




	do
	{
		const uint64 common_length = sizeof(executable)
								   + path_buffer_length * sizeof(wchar_t)
								   + folder_buffer_length * sizeof(wchar_t)
								   + name_buffer_length * sizeof(wchar_t)
								   + extension_buffer_length * sizeof(wchar_t)
								   + name_without_extension_buffer_length * sizeof(wchar_t);




		byte * Общий_Блок_Памяти = memory_allocate(common_length, executing_of_error);

		if (Общий_Блок_Памяти == null)
		{
			if (executing_of_error == false)
			{
				error_uint64("executable_get() - error in memory_allocate(). common_length = ", common_length);
			}

			break;
		}




		uint Смещение = 0;




		Экземпляр = (executable *)(Общий_Блок_Памяти + Смещение);

		Смещение += sizeof(executable);




		Экземпляр->path = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += path_buffer_length * sizeof(wchar_t);




		Экземпляр->folder = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += folder_buffer_length * sizeof(wchar_t);




		Экземпляр->name = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += name_buffer_length * sizeof(wchar_t);




		Экземпляр->extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += extension_buffer_length * sizeof(wchar_t);




		Экземпляр->name_without_extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += name_without_extension_buffer_length * sizeof(wchar_t);




		Экземпляр->path[0] = 0;

		Экземпляр->folder[0] = 0;

		Экземпляр->name[0] = 0;

		Экземпляр->extension[0] = 0;

		Экземпляр->name_without_extension[0] = 0;




		uint32 Количество = Windows::GetModuleFileNameW(null, Экземпляр->path, path_buffer_length);

		if(Количество == 0)
		{
			if (executing_of_error == false)
			{
				error_last();

				error("executable_get() - error in Windows::GetModuleFileNameW()");
			}

			break;
		}




		// На всякий случай, финализируем строку нулём

		if (Количество >= path_buffer_length)
		{
			Количество = path_buffer_length - 1;
		}

		Экземпляр->path[Количество] = 0;




		// Copy path to folder

		if (!wchar_t_append(Экземпляр->folder, folder_buffer_length, Экземпляр->path, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("executable_get() - error in wchar_t_append() - 1");
			}

			break;
		}




		int32 Индекс = (int32)Количество;

		while (--Индекс >= 0)
		{
			if (Экземпляр->folder[Индекс] == '\\')
			{
				break;
			}
		}

		if (Индекс < 0)
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - strange: it is not possible to find \"\\\" in the path returned by Windows::GetModuleFileNameW() = \"", Экземпляр->folder, L"\"");
			}

			break;
		}




		// Copy name of executable

		if (!wchar_t_append(Экземпляр->name, name_buffer_length, Экземпляр->folder + Индекс + 1, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("executable_get() - error in wchar_t_append() - 2");
			}

			break;
		}




		// End folder after slash

		Экземпляр->folder[Индекс + 1] = 0;

		if (!wchar_t_append(Экземпляр->name_without_extension, name_without_extension_buffer_length, Экземпляр->name, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("executable_get() - error in wchar_t_append() - 3");
			}

			break;
		}




		// Ищем последнюю точку в имени файла
		wchar_t * LastDotPointer = wcsrchr(Экземпляр->name_without_extension, L'.');

		// Если точка в имени файла присутствует
		if (LastDotPointer != null)
		{
			if (!wchar_t_append(Экземпляр->extension, extension_buffer_length, LastDotPointer, executing_of_error))
			{
				if (executing_of_error == false)
				{
					error("executable_get() - error in wchar_t_append() - 4");
				}

				break;
			}

			*LastDotPointer = 0;
		}




		Общий_Экземпляр = Экземпляр;

		Результат = true;

	} while(false);




	if (Результат == false)
	{
		if (Экземпляр != null)
		{
			memory_free(Экземпляр, executing_of_error);
		}

		return null;
	}




	return Общий_Экземпляр;
}
