#include "..\..\common\targetver.h"
#include "..\..\common\framework.h"

#include "..\..\common\generic.h"
#include "..\errors\errors.h"
#include "..\strings\strings.h"

bool
execute(const wchar_t * executable, const wchar_t * command_line){
	const uint32 buffer_length = 2048;
	wchar_t buffer[buffer_length];
	buffer[0] = 0;
	if(!wchar_t_append(buffer, buffer_length, L"\"")) buffer[0] = 0;
	if(!wchar_t_append(buffer, buffer_length, executable)) buffer[0] = 0;
	if(!wchar_t_append(buffer, buffer_length, L"\" ")) buffer[0] = 0;
	if(command_line) if(!wchar_t_append(buffer, buffer_length, command_line)) buffer[0] = 0;

	STARTUPINFOW startup_info;
	memset(&startup_info, 0, sizeof(STARTUPINFOW));
	startup_info.cb = sizeof(STARTUPINFOW);
	PROCESS_INFORMATION process_information;
	BOOL result = CreateProcessW(executable, buffer, null, null, FALSE, NORMAL_PRIORITY_CLASS, null, null, &startup_info, &process_information);
	if(result) return true;

	error_last();
	error(L"execute() - error in CreateProcessW(). executable = \"", executable, L"\"");
	return false;
}
