#include <string.h>
#include <stdio.h>
#include <stdlib.h>

namespace Windows {
	#include "..\..\common\targetver.h"
	#include <windows.h>
}

#include "..\..\common\generic.h"
#include "..\errors\errors.h"
#include "..\memory\memory.h"
#include "..\strings\strings.h"
#include "executable.h"

executable_structure *
executable = null;

/* Length of buffers in symbols */
#define path_buffer_length (4 * 1024)
#define folder_buffer_length path_buffer_length
#define name_buffer_length (512)
#define extension_buffer_length name_buffer_length
#define name_without_extension_buffer_length name_buffer_length

bool
executable_initialize(){
	if(executable) return true;

	bool result = false;

	do {
		const uint64 common_length = sizeof(executable_structure)
									+ path_buffer_length * sizeof(wchar_t)
									+ folder_buffer_length * sizeof(wchar_t)
									+ name_buffer_length * sizeof(wchar_t)
									+ extension_buffer_length * sizeof(wchar_t)
									+ name_without_extension_buffer_length * sizeof(wchar_t);

		byte * common = memory_allocate(common_length);
		if(!common){
			error_uint64("executable_initialize() - error in memory_allocate(). common_length = ", common_length);
			break;
		}

		uint offset = 0;

		executable = (executable_structure *)(common + offset);
		offset += sizeof(executable_structure);

		executable->path = (wchar_t *)(common + offset);
		offset += path_buffer_length * sizeof(wchar_t);

		executable->folder = (wchar_t *)(common + offset);
		offset += folder_buffer_length * sizeof(wchar_t);

		executable->name = (wchar_t *)(common + offset);
		offset += name_buffer_length * sizeof(wchar_t);

		executable->extension = (wchar_t *)(common + offset);
		offset += extension_buffer_length * sizeof(wchar_t);

		executable->name_without_extension = (wchar_t *)(common + offset);
		//offset += name_without_extension_buffer_length * sizeof(wchar_t);

		/* executable->path[0] = 0; - no, because it will be filled by GetModuleFileNameW() */
		executable->folder[0] = 0;
		executable->name[0] = 0;
		executable->extension[0] = 0;
		executable->name_without_extension[0] = 0;

		uint32 count = Windows::GetModuleFileNameW(null, executable->path, path_buffer_length);
		if(!count){
			error_last();
			error("executable_initialize() - error in Windows::GetModuleFileNameW()");
			break;
		}

		if(count >= path_buffer_length) count = path_buffer_length - 1;
		executable->path[count] = 0;

		/* Copy path to folder */
		if(!wchar_t_append(executable->folder, folder_buffer_length, executable->path)){
			error("executable_initialize() - error in wchar_t_append() - 1");
			break;
		}

		int32 index = (int32)count;
		while(--index >= 0) if(executable->folder[index] == '\\') break;
		if(index < 0){
			error(L"executable_initialize() - strange: it is not possible to find \"\\\" in the path returned by Windows::GetModuleFileNameW() = \"", executable->folder, L"\"");
			break;
		}

		/* Copy name of executable */
		if(!wchar_t_append(executable->name, name_buffer_length, executable->folder + index + 1)){
			error("executable_initialize() - error in wchar_t_append() - 2");
			break;
		}

		/* End folder after slash */
		executable->folder[index + 1] = 0;

		if (!wchar_t_append(executable->name_without_extension, name_without_extension_buffer_length, executable->name)) {
			error("executable_initialize() - error in wchar_t_append() - 3");
			break;
		}

		// Ищем последнюю точку в имени файла
		wchar_t * LastDotPointer = wcsrchr(executable->name_without_extension, L'.');

		// Если точка в имени файла присуцтвует
		if (LastDotPointer) {
			if (!wchar_t_append(executable->extension, extension_buffer_length, LastDotPointer)) {
				error("executable_initialize() - error in wchar_t_append() - 4");
				break;
			}

			*LastDotPointer = 0;
		}

		result = true;
	} while(null);

	if(!result) executable_release();

	return result;
}

proc
executable_release(){
	if(!executable) return;

	memory_free(executable);
	executable = null;
}
