#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NON_CONFORMING_SWPRINTFS
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>

namespace Windows {
	#include "..\..\common\targetver.h"
	#include <windows.h>
}

#include "..\..\common\generic.h"
#include "..\time\time.h"
#include "..\strings\strings.h"
#include "..\files\files.h"
#include "..\mutexes\mutexes.h"
#include "..\executable\executable.h"
#include "errors.h"

static
mutex_body
mutex;

static
bool
initialized = false;

bool
execution_of_error = false;

proc
errors_initialize(){
	if(initialized) return;

	mutex_initialize(&mutex);
	initialized = true;
}

proc
errors_release(){
	if(!initialized) return;

	mutex_release(&mutex);
	initialized = false;
}

static
proc
error(const symbol_encoding encoding, const uint32 count, ...){
	if(initialized) mutex_lock(&mutex);

	execution_of_error = true;

	va_list strings;
	va_start(strings, count);

	file_handle file = null;

	do {
		const uint32 file_name_length = 4 * 1024;

		wchar_t file_name[file_name_length];

		file_name[0] = 0;
		if (executable) {
			if (!wchar_t_append(file_name, file_name_length, executable->folder)) break;
			if (!wchar_t_append(file_name, file_name_length, executable->name_without_extension)) break;
			if (!wchar_t_append(file_name, file_name_length, L".")) break;
		}
		if(!wchar_t_append(file_name, file_name_length, L"errors.txt")) break;

		bool PlaceByteOrderMark = false;

		bool FileExists;
		if (does_file_exist(file_name, &FileExists)) {
			if (!FileExists) {
				PlaceByteOrderMark = true;
			}
		}

		file = file_open(file_name, access_write, share_read);
		if(!file) break;

		if (PlaceByteOrderMark) {
			byte ByteOrderMark[3] = { 0xEF, 0xBB, 0xBF };
			if (!file_write(file, ByteOrderMark, 3)) break;
		}

		if(!file_set_position(file, file_end, 0)) break;

		const uint32 buffer_length = 1024;
		char buffer[buffer_length];

		milli_seconds current_time;
		if(!milliseconds_since_unix_epoch(&current_time)) { current_time.seconds = 0; current_time.milliseconds = 0; }

		time_fields fields;
		if(!seconds_to_local_time(current_time.seconds, &fields)) memset(&fields, 0, sizeof(fields));

		snprintf(buffer, buffer_length, "%04u.%02u.%02u %02u:%02u:%02u.%03u - ", fields.year, fields.month, fields.day, fields.hour, fields.minute, fields.second, current_time.milliseconds);
		buffer[buffer_length - 1] = 0;
		normalize_char_to_utf8(buffer);
		if(!file_write(file, (byte *)buffer, (uint32)utf8_length_in_bytes(buffer))) break;

		bool nested_break = false;
		for(uint32 i = 0; i < count; i++){
			if(encoding == encoding_char){
				const char * string = va_arg(strings, const char *);
				buffer[0] = 0;
				char_append(buffer, buffer_length, string);
				normalize_char_to_utf8(buffer);
				if(!file_write(file, (byte *)buffer, (uint32)utf8_length_in_bytes(buffer))) { nested_break = true; break; }
			}
			else if(encoding == encoding_microsoft_wchar_t){
				const wchar_t * string = va_arg(strings, const wchar_t *);
				convert_utf_16_le_to_utf8(string, (byte *)buffer, buffer_length);
				if(!file_write(file, (byte *)buffer, (uint32)utf8_length_in_bytes(buffer))) { nested_break = true; break; }
			}
		}
		if(nested_break) break;

		const char * new_line = "\r\n";
		if(!file_write(file, (byte *)new_line, (uint32)utf8_length_in_bytes(new_line))) break;

		break;
	} while(true);

	file_close(file);
	va_end(strings);

	execution_of_error = false;

	if(initialized) mutex_unlock(&mutex);
}

extern "C"
proc
error(const char * message) { error(encoding_char, 1, message); }

proc
error(const char * message0, const char * message1) { error(encoding_char, 2, message0, message1); }

proc
error(const char * message0, const char * message1, const char * message2) { error(encoding_char, 3, message0, message1, message2); }

proc
error(const wchar_t * message) { error(encoding_microsoft_wchar_t, 1, message); }

proc
error(const wchar_t * message0, const wchar_t * message1) { error(encoding_microsoft_wchar_t, 2, message0, message1); }

proc
error(const wchar_t * message0, const wchar_t * message1, const wchar_t * message2) { error(encoding_microsoft_wchar_t, 3, message0, message1, message2); }

proc
error_uint64(const char * string, const uint64 value){
	const uint32 buffer_length = 50;
	char buffer[buffer_length];
	snprintf(buffer, buffer_length, "%llu", value);
	buffer[buffer_length - 1] = 0;
	error(string, buffer);
}

proc
error_hexadecimal(const char * string, const uint64 value){
	const uint32 buffer_length = 50;
	char buffer[buffer_length];
	snprintf(buffer, buffer_length, "0x%llX", value);
	buffer[buffer_length - 1] = 0;
	error(string, buffer);
}

proc
error_real64(const char * string, const real64 value){
	const uint32 buffer_length = 400;
	char buffer[buffer_length];
	snprintf(buffer, buffer_length, "%.15lf", value);
	buffer[buffer_length - 1] = 0;
	error(string, buffer);
}

proc
error_memory(const char * string, const byte * memory, const uint length){
	const uint buffer_length = 8 * 1024;
	char buffer[buffer_length];

	uint memory_length = less(length, (buffer_length - 1) / 2);

	for(uint index = 0; index < memory_length; index++){
		uint8 low = memory[index] & 0x0F;
		if(low < 10)  buffer[2 * (memory_length - index) - 1] = 0x30 + low;
		else          buffer[2 * (memory_length - index) - 1] = 0x41 + low - 10;

		uint8 high = memory[index] >> 4;
		if(high < 10) buffer[2 * (memory_length - index) - 2] = 0x30 + high;
		else          buffer[2 * (memory_length - index) - 2] = 0x41 + high - 10;
	}

	buffer[2 * memory_length] = 0;

	error(string, buffer);
}

static
const char *
errno_names_0_42[] = {
"",					//[ 0]
"EPERM",			//[ 1]
"ENOENT",			//[ 2]
"ESRCH",			//[ 3]
"EINTR",			//[ 4]
"EIO",				//[ 5]
"ENXIO",			//[ 6]
"E2BIG",			//[ 7]
"ENOEXEC",			//[ 8]
"EBADF",			//[ 9]
"ECHILD",			//[10]
"EAGAIN",			//[11]
"ENOMEM",			//[12]
"EACCES",			//[13]
"EFAULT",			//[14]
"",					//[15]
"EBUSY",			//[16]
"EEXIST",			//[17]
"EXDEV",			//[18]
"ENODEV",			//[19]
"ENOTDIR",			//[20]
"EISDIR",			//[21]
"EINVAL",			//[22]
"ENFILE",			//[23]
"EMFILE",			//[24]
"ENOTTY",			//[25]
"",					//[26]
"EFBIG",			//[27]
"ENOSPC",			//[28]
"ESPIPE",			//[29]
"EROFS",			//[30]
"EMLINK",			//[31]
"EPIPE",			//[32]
"EDOM",				//[33]
"ERANGE",			//[34]
"",					//[35]
"EDEADLK",			//[36]
"",					//[37]
"ENAMETOOLONG",		//[38]
"ENOLCK",			//[39]
"ENOSYS",			//[40]
"ENOTEMPTY",		//[41]
"EILSEQ"			//[42]
};

static
const char *
errno_name_80 = "STRUNCATE";

static
const char *
errno_names_100_140[] = {
"EADDRINUSE",		//[100]
"EADDRNOTAVAIL",	//[101]
"EAFNOSUPPORT",		//[102]
"EALREADY",			//[103]
"EBADMSG",			//[104]
"ECANCELED",		//[105]
"ECONNABORTED",		//[106]
"ECONNREFUSED",		//[107]
"ECONNRESET",		//[108]
"EDESTADDRREQ",		//[109]
"EHOSTUNREACH",		//[110]
"EIDRM",			//[111]
"EINPROGRESS",		//[112]
"EISCONN",			//[113]
"ELOOP",			//[114]
"EMSGSIZE",			//[115]
"ENETDOWN",			//[116]
"ENETRESET",		//[117]
"ENETUNREACH",		//[118]
"ENOBUFS",			//[119]
"ENODATA",			//[120]
"ENOLINK",			//[121]
"ENOMSG",			//[122]
"ENOPROTOOPT",		//[123]
"ENOSR",			//[124]
"ENOSTR",			//[125]
"ENOTCONN",			//[126]
"ENOTRECOVERABLE",	//[127]
"ENOTSOCK",			//[128]
"ENOTSUP",			//[129]
"EOPNOTSUPP",		//[130]
"EOTHER",			//[131]
"EOVERFLOW",		//[132]
"EOWNERDEAD",		//[133]
"EPROTO",			//[134]
"EPROTONOSUPPORT",	//[135]
"EPROTOTYPE",		//[136]
"ETIME",			//[137]
"ETIMEDOUT",		//[138]
"ETXTBSY",			//[139]
"EWOULDBLOCK"		//[140]
};

static
const char *
errno_messages[] = {
"No error",								//[ 0]
"Operation not permitted",				//[ 1]
"No such file or directory",			//[ 2]
"No such process",						//[ 3]
"Interrupted function call",			//[ 4]
"Input/output error",					//[ 5]
"No such device or address",			//[ 6]
"Arg list too long",					//[ 7]
"Exec format error",					//[ 8]
"Bad file descriptor",					//[ 9]
"No child processes",					//[10]
"Resource temporarily unavailable",		//[11]
"Not enough space",						//[12]
"Permission denied",					//[13]
"Bad address",							//[14]
"Unknown error",						//[15]
"Resource device",						//[16]
"File exists",							//[17]
"Improper link",						//[18]
"No such device",						//[19]
"Not a directory",						//[20]
"Is a directory",						//[21]
"Invalid argument",						//[22]
"Too many open files in system",		//[23]
"Too many open files",					//[24]
"Inappropriate I/O control operation",	//[25]
"Unknown error",						//[26]
"File too large",						//[27]
"No space left on device",				//[28]
"Invalid seek",							//[29]
"Read-only file system",				//[30]
"Too many links",						//[31]
"Broken pipe",							//[32]
"Domain error",							//[33]
"Result too large",						//[34]
"Unknown error",						//[35]
"Resource deadlock avoided",			//[36]
"Unknown error",						//[37]
"Filename too long",					//[38]
"No locks available",					//[39]
"Function not implemented",				//[40]
"Directory not empty",					//[41]
"Illegal byte sequence"					//[42]
};

extern "C"
proc
error_errno(){
	int saved_errno = errno;
	error_uint64("errno = ", saved_errno);

	const char * errno_name = "";
	if(saved_errno >= 0 && saved_errno <= 42) errno_name = errno_names_0_42[saved_errno];
	else if(saved_errno == 80) errno_name = errno_name_80;
	else if(saved_errno >= 100 && saved_errno <= 140) errno_name = errno_names_100_140[saved_errno - 100];
	error("errno_name = ", errno_name);

	const char * errno_message = "Unknown error";
	if(saved_errno >= 0 && saved_errno <= 42) errno_message = errno_messages[saved_errno];
	error("errno_message = ", errno_message);
}

static
proc
error_format_message(const uint32 error_code){
	const uint32 buffer_length = 512;
	wchar_t buffer[buffer_length];
	/* MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US) */
	Windows::DWORD language_id = (((Windows::WORD)(SUBLANG_ENGLISH_US)) << 10) | (Windows::WORD)(LANG_ENGLISH);
	Windows::DWORD result = Windows::FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, null, error_code, language_id, (Windows::LPWSTR)buffer, buffer_length, null);
	if(!result) return;

	buffer[buffer_length - 1] = 0;
	uint message_length = wcslen(buffer);
	if(message_length > 2){
		if(buffer[message_length - 1] == '\n') buffer[message_length - 1] = 0;
		if(buffer[message_length - 2] == '\r') buffer[message_length - 2] = 0;
	}

	error(L"error_message = ", buffer);
}

proc
error_last(){
	uint32 last_error = Windows::GetLastError();
	error_uint64("GetLastError() = ", last_error);
	error_format_message(last_error);
}

proc
error_code(uint32 code) {
	error_uint64("error code = ", code);
	error_format_message(code);
}

extern "C"
proc
error_wsa(){
	#pragma comment(lib, "Ws2_32.lib")
	uint32 wsa_last_error = Windows::WSAGetLastError();
	error_uint64("WSAGetLastError() = ", wsa_last_error);
	error_format_message(wsa_last_error);
}

static
const char *
common_dialog_error_names_0001_000C[] = {
	"CDERR_STRUCTSIZE",			/* [0x0001] */
	"CDERR_INITIALIZATION",		/* [0x0002] */
	"CDERR_NOTEMPLATE",			/* [0x0003] */
	"CDERR_NOHINSTANCE",		/* [0x0004] */
	"CDERR_LOADSTRFAILURE",		/* [0x0005] */
	"CDERR_FINDRESFAILURE",		/* [0x0006] */
	"CDERR_LOADRESFAILURE",		/* [0x0007] */
	"CDERR_LOCKRESFAILURE",		/* [0x0008] */
	"CDERR_MEMALLOCFAILURE",	/* [0x0009] */
	"CDERR_MEMLOCKFAILURE",		/* [0x000A] */
	"CDERR_NOHOOK",				/* [0x000B] */
	"CDERR_REGISTERMSGFAIL"		/* [0x000C] */
};

static
const char *
common_dialog_error_messages_0001_000C[] = {
	/* [0x0001] */
	"The lStructSize member of the initialization structure for the corresponding common dialog box is invalid.",
	/* [0x0002] */
	"The common dialog box function failed during initialization. This error often occurs when sufficient memory is not available.",
	/* [0x0003] */
	"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding template.",
	/* [0x0004] */
	"The ENABLETEMPLATE flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a corresponding instance handle.",
	/* [0x0005] */
	"The common dialog box function failed to load a specified string.",
	/* [0x0006] */
	"The common dialog box function failed to find a specified resource.",
	/* [0x0007] */
	"The common dialog box function failed to load a specified resource.",
	/* [0x0008] */
	"The common dialog box function failed to lock a specified resource.",
	/* [0x0009] */
	"The common dialog box function was unable to allocate memory for internal structures.",
	/* [0x000A] */
	"The common dialog box function was unable to lock the memory associated with a handle.",
	/* [0x000B] */
	"The ENABLEHOOK flag was set in the Flags member of the initialization structure for the corresponding common dialog box, but you failed to provide a pointer to a corresponding hook procedure.",
	/* [0x000C] */
	"The RegisterWindowMessage function returned an error code when it was called by the common dialog box function."
};

static
const char *
common_dialog_error_names_1001_100C[] = {
	"PDERR_SETUPFAILURE",		/* [0x1001] */
	"PDERR_PARSEFAILURE",		/* [0x1002] */
	"PDERR_RETDEFFAILURE",		/* [0x1003] */
	"PDERR_LOADDRVFAILURE",		/* [0x1004] */
	"PDERR_GETDEVMODEFAIL",		/* [0x1005] */
	"PDERR_INITFAILURE",		/* [0x1006] */
	"PDERR_NODEVICES",			/* [0x1007] */
	"PDERR_NODEFAULTPRN",		/* [0x1008] */
	"PDERR_DNDMMISMATCH",		/* [0x1009] */
	"PDERR_CREATEICFAILURE",	/* [0x100A] */
	"PDERR_PRINTERNOTFOUND",	/* [0x100B] */
	"PDERR_DEFAULTDIFFERENT"	/* [0x100C] */
};

static
const char *
common_dialog_error_messages_1001_100C[] = {
	/* [0x1001] */
	"The PrintDlg function failed to load the required resources.",
	/* [0x1002] */
	"The PrintDlg function failed to parse the strings in the [devices] section of the WIN.INI file.",
	/* [0x1003] */
	"The PD_RETURNDEFAULT flag was specified in the Flags member of the PRINTDLG structure, but the hDevMode or hDevNames member was not NULL.",
	/* [0x1004] */
	"The PrintDlg function failed to load the device driver for the specified printer.",
	/* [0x1005] */
	"The printer driver failed to initialize a DEVMODE structure.",
	/* [0x1006] */
	"The PrintDlg function failed during initialization, and there is no more specific extended error code to describe the failure. This is the generic default error code for the function.",
	/* [0x1007] */
	"No printer drivers were found.",
	/* [0x1008] */
	"A default printer does not exist.",
	/* [0x1009] */
	"The data in the DEVMODE and DEVNAMES structures describes two different printers.",
	/* [0x100A] */
	"The PrintDlg function failed when it attempted to create an information context.",
	/* [0x100B] */
	"The [devices] section of the WIN.INI file did not contain an entry for the requested printer.",
	/* [0x100C] */
	"You called the PrintDlg function with the DN_DEFAULTPRN flag specified in the wDefault member of the DEVNAMES structure, but the printer described by the other structure members did not match the current default printer. This error occurs when you store the DEVNAMES structure, and the user changes the default printer by using the Control Panel.	To use the printer described by the DEVNAMES structure, clear the DN_DEFAULTPRN flag and call PrintDlg again. To use the default printer, replace the DEVNAMES structure(and the structure, if one exists) with NULL; and call PrintDlg again."
};

static
const char *
common_dialog_error_names_2001_2002[] = {
	"CFERR_NOFONTS",			/* [0x2001] */
	"CFERR_MAXLESSTHANMIN"		/* [0x2002] */
};

static
const char *
common_dialog_error_messages_2001_2002[] = {
	/* [0x2001] */
	"No fonts exist.",
	/* [0x2002] */
	"The size specified in the nSizeMax member of the CHOOSEFONT structure is less than the size specified in the nSizeMin member."
};

static
const char *
common_dialog_error_names_3001_3003[] = {
	"FNERR_SUBCLASSFAILURE",	/* [0x3001] */
	"FNERR_INVALIDFILENAME",	/* [0x3002] */
	"FNERR_BUFFERTOOSMALL"		/* [0x3003] */
};

static
const char *
common_dialog_error_messages_3001_3003[] = {
	/* [0x3001] */
	"An attempt to subclass a list box failed because sufficient memory was not available.",
	/* [0x3002] */
	"A file name is invalid.",
	/* [0x3003] */
	"The buffer pointed to by the lpstrFile member of the OPENFILENAME structure is too small for the file name specified by the user. The first two bytes of the lpstrFile buffer contain an integer value specifying the size required to receive the full name, in characters."
};

static
const char *
common_dialog_error_name_4001 = "FRERR_BUFFERLENGTHZERO";

static
const char *
common_dialog_error_message_4001 = "A member of the FINDREPLACE structure points to an invalid buffer.";

static
const char *
common_dialog_error_name_FFFF = "CDERR_DIALOGFAILURE";

static
const char *
common_dialog_error_message_FFFF = "The dialog box could not be created. The common dialog box function's call to the DialogBox function failed. For example, this error occurs if the common dialog box call specifies an invalid window handle.";

proc
error_common_dialog(){
	uint32 error_code = Windows::CommDlgExtendedError();
	error_uint64("CommDlgExtendedError() = ", error_code);
	error_format_message(error_code);

	const char * name = "";
	if(error_code >= 0x0001 && error_code <= 0x000C) name = common_dialog_error_names_0001_000C[error_code - 0x0001];
	else if(error_code >= 0x1001 && error_code <= 0x100C) name = common_dialog_error_names_1001_100C[error_code - 0x1001];
	else if(error_code >= 0x2001 && error_code <= 0x2002) name = common_dialog_error_names_2001_2002[error_code - 0x2001];
	else if(error_code >= 0x3001 && error_code <= 0x3003) name = common_dialog_error_names_3001_3003[error_code - 0x3001];
	else if(error_code == 0x4001) name = common_dialog_error_name_4001;
	else if(error_code == 0xFFFF) name = common_dialog_error_name_FFFF;
	error("common dialog error_name = ", name);

	const char * message = "";
	if(error_code >= 0x0001 && error_code <= 0x000C) message = common_dialog_error_messages_0001_000C[error_code - 0x0001];
	else if(error_code >= 0x1001 && error_code <= 0x100C) message = common_dialog_error_messages_1001_100C[error_code - 0x1001];
	else if(error_code >= 0x2001 && error_code <= 0x2002) message = common_dialog_error_messages_2001_2002[error_code - 0x2001];
	else if(error_code >= 0x3001 && error_code <= 0x3003) message = common_dialog_error_messages_3001_3003[error_code - 0x3001];
	else if(error_code == 0x4001) message = common_dialog_error_message_4001;
	else if(error_code == 0xFFFF) message = common_dialog_error_message_FFFF;
	error("common dialog error_message = ", message);
}

proc
error_window_message_mnemonic(uint32 WindowMessage) {
	char * Mnemonic = null;

	switch (WindowMessage) {
		case WM_NULL: { Mnemonic = "WM_NULL"; break; }
		case WM_CREATE: { Mnemonic = "WM_CREATE"; break; }
		case WM_DESTROY: { Mnemonic = "WM_DESTROY"; break; }
		case WM_MOVE: { Mnemonic = "WM_MOVE"; break; }
		case WM_SIZE: { Mnemonic = "WM_SIZE"; break; }
		case WM_ACTIVATE: { Mnemonic = "WM_ACTIVATE"; break; }

		case WM_SETFOCUS: { Mnemonic = "WM_SETFOCUS"; break; }
		case WM_KILLFOCUS: { Mnemonic = "WM_KILLFOCUS"; break; }
		case WM_ENABLE: { Mnemonic = "WM_ENABLE"; break; }
		case WM_SETREDRAW: { Mnemonic = "WM_SETREDRAW"; break; }
		case WM_SETTEXT: { Mnemonic = "WM_SETTEXT"; break; }
		case WM_GETTEXT: { Mnemonic = "WM_GETTEXT"; break; }
		case WM_GETTEXTLENGTH: { Mnemonic = "WM_GETTEXTLENGTH"; break; }
		case WM_PAINT: { Mnemonic = "WM_PAINT"; break; }
		case WM_CLOSE: { Mnemonic = "WM_CLOSE"; break; }

		case WM_QUERYENDSESSION: { Mnemonic = "WM_QUERYENDSESSION"; break; }
		case WM_QUERYOPEN: { Mnemonic = "WM_QUERYOPEN"; break; }
		case WM_ENDSESSION: { Mnemonic = "WM_ENDSESSION"; break; }

		case WM_QUIT: { Mnemonic = "WM_QUIT"; break; }
		case WM_ERASEBKGND: { Mnemonic = "WM_ERASEBKGND"; break; }
		case WM_SYSCOLORCHANGE: { Mnemonic = "WM_SYSCOLORCHANGE"; break; }
		case WM_SHOWWINDOW: { Mnemonic = "WM_SHOWWINDOW"; break; }
		case WM_WININICHANGE: { Mnemonic = "WM_WININICHANGE"; break; }

		case WM_DEVMODECHANGE: { Mnemonic = "WM_DEVMODECHANGE"; break; }
		case WM_ACTIVATEAPP: { Mnemonic = "WM_ACTIVATEAPP"; break; }
		case WM_FONTCHANGE: { Mnemonic = "WM_FONTCHANGE"; break; }
		case WM_TIMECHANGE: { Mnemonic = "WM_TIMECHANGE"; break; }
		case WM_CANCELMODE: { Mnemonic = "WM_CANCELMODE"; break; }
		case WM_SETCURSOR: { Mnemonic = "WM_SETCURSOR"; break; }
		case WM_MOUSEACTIVATE: { Mnemonic = "WM_MOUSEACTIVATE"; break; }
		case WM_CHILDACTIVATE: { Mnemonic = "WM_CHILDACTIVATE"; break; }
		case WM_QUEUESYNC: { Mnemonic = "WM_QUEUESYNC"; break; }
		case WM_GETMINMAXINFO: { Mnemonic = "WM_GETMINMAXINFO"; break; }

		case WM_PAINTICON: { Mnemonic = "WM_PAINTICON"; break; }
		case WM_ICONERASEBKGND: { Mnemonic = "WM_ICONERASEBKGND"; break; }
		case WM_NEXTDLGCTL: { Mnemonic = "WM_NEXTDLGCTL"; break; }
		case WM_SPOOLERSTATUS: { Mnemonic = "WM_SPOOLERSTATUS"; break; }
		case WM_DRAWITEM: { Mnemonic = "WM_DRAWITEM"; break; }
		case WM_MEASUREITEM: { Mnemonic = "WM_MEASUREITEM"; break; }
		case WM_DELETEITEM: { Mnemonic = "WM_DELETEITEM"; break; }
		case WM_VKEYTOITEM: { Mnemonic = "WM_VKEYTOITEM"; break; }
		case WM_CHARTOITEM: { Mnemonic = "WM_CHARTOITEM"; break; }
		case WM_SETFONT: { Mnemonic = "WM_SETFONT"; break; }
		case WM_GETFONT: { Mnemonic = "WM_GETFONT"; break; }
		case WM_SETHOTKEY: { Mnemonic = "WM_SETHOTKEY"; break; }
		case WM_GETHOTKEY: { Mnemonic = "WM_GETHOTKEY"; break; }
		case WM_QUERYDRAGICON: { Mnemonic = "WM_QUERYDRAGICON"; break; }
		case WM_COMPAREITEM: { Mnemonic = "WM_COMPAREITEM"; break; }

		case WM_GETOBJECT: { Mnemonic = "WM_GETOBJECT"; break; }

		case WM_COMPACTING: { Mnemonic = "WM_COMPACTING"; break; }
		case WM_COMMNOTIFY: { Mnemonic = "WM_COMMNOTIFY"; break; }
		case WM_WINDOWPOSCHANGING: { Mnemonic = "WM_WINDOWPOSCHANGING"; break; }
		case WM_WINDOWPOSCHANGED: { Mnemonic = "WM_WINDOWPOSCHANGED"; break; }

		case WM_POWER: { Mnemonic = "WM_POWER"; break; }

		case WM_COPYDATA: { Mnemonic = "WM_COPYDATA"; break; }
		case WM_CANCELJOURNAL: { Mnemonic = "WM_CANCELJOURNAL"; break; }

		case WM_NOTIFY: { Mnemonic = "WM_NOTIFY"; break; }
		case WM_INPUTLANGCHANGEREQUEST: { Mnemonic = "WM_INPUTLANGCHANGEREQUEST"; break; }
		case WM_INPUTLANGCHANGE: { Mnemonic = "WM_INPUTLANGCHANGE"; break; }
		case WM_TCARD: { Mnemonic = "WM_TCARD"; break; }
		case WM_HELP: { Mnemonic = "WM_HELP"; break; }
		case WM_USERCHANGED: { Mnemonic = "WM_USERCHANGED"; break; }
		case WM_NOTIFYFORMAT: { Mnemonic = "WM_NOTIFYFORMAT"; break; }

		case WM_CONTEXTMENU: { Mnemonic = "WM_CONTEXTMENU"; break; }
		case WM_STYLECHANGING: { Mnemonic = "WM_STYLECHANGING"; break; }
		case WM_STYLECHANGED: { Mnemonic = "WM_STYLECHANGED"; break; }
		case WM_DISPLAYCHANGE: { Mnemonic = "WM_DISPLAYCHANGE"; break; }
		case WM_GETICON: { Mnemonic = "WM_GETICON"; break; }
		case WM_SETICON: { Mnemonic = "WM_SETICON"; break; }

		case WM_NCCREATE: { Mnemonic = "WM_NCCREATE"; break; }
		case WM_NCDESTROY: { Mnemonic = "WM_NCDESTROY"; break; }
		case WM_NCCALCSIZE: { Mnemonic = "WM_NCCALCSIZE"; break; }
		case WM_NCHITTEST: { Mnemonic = "WM_NCHITTEST"; break; }
		case WM_NCPAINT: { Mnemonic = "WM_NCPAINT"; break; }
		case WM_NCACTIVATE: { Mnemonic = "WM_NCACTIVATE"; break; }
		case WM_GETDLGCODE: { Mnemonic = "WM_GETDLGCODE"; break; }

		case WM_SYNCPAINT: { Mnemonic = "WM_SYNCPAINT"; break; }

		case WM_NCMOUSEMOVE: { Mnemonic = "WM_NCMOUSEMOVE"; break; }
		case WM_NCLBUTTONDOWN: { Mnemonic = "WM_NCLBUTTONDOWN"; break; }
		case WM_NCLBUTTONUP: { Mnemonic = "WM_NCLBUTTONUP"; break; }
		case WM_NCLBUTTONDBLCLK: { Mnemonic = "WM_NCLBUTTONDBLCLK"; break; }
		case WM_NCRBUTTONDOWN: { Mnemonic = "WM_NCRBUTTONDOWN"; break; }
		case WM_NCRBUTTONUP: { Mnemonic = "WM_NCRBUTTONUP"; break; }
		case WM_NCRBUTTONDBLCLK: { Mnemonic = "WM_NCRBUTTONDBLCLK"; break; }
		case WM_NCMBUTTONDOWN: { Mnemonic = "WM_NCMBUTTONDOWN"; break; }
		case WM_NCMBUTTONUP: { Mnemonic = "WM_NCMBUTTONUP"; break; }
		case WM_NCMBUTTONDBLCLK: { Mnemonic = "WM_NCMBUTTONDBLCLK"; break; }

		case WM_NCXBUTTONDOWN: { Mnemonic = "WM_NCXBUTTONDOWN"; break; }
		case WM_NCXBUTTONUP: { Mnemonic = "WM_NCXBUTTONUP"; break; }
		case WM_NCXBUTTONDBLCLK: { Mnemonic = "WM_NCXBUTTONDBLCLK"; break; }

		case WM_INPUT_DEVICE_CHANGE: { Mnemonic = "WM_INPUT_DEVICE_CHANGE"; break; }

		case WM_INPUT: { Mnemonic = "WM_INPUT"; break; }

		case WM_KEYDOWN: { Mnemonic = "WM_KEYDOWN"; break; }
		case WM_KEYUP: { Mnemonic = "WM_KEYUP"; break; }
		case WM_CHAR: { Mnemonic = "WM_CHAR"; break; }
		case WM_DEADCHAR: { Mnemonic = "WM_DEADCHAR"; break; }
		case WM_SYSKEYDOWN: { Mnemonic = "WM_SYSKEYDOWN"; break; }
		case WM_SYSKEYUP: { Mnemonic = "WM_SYSKEYUP"; break; }
		case WM_SYSCHAR: { Mnemonic = "WM_SYSCHAR"; break; }
		case WM_SYSDEADCHAR: { Mnemonic = "WM_SYSDEADCHAR"; break; }
		case WM_UNICHAR: { Mnemonic = "WM_UNICHAR"; break; }
		case UNICODE_NOCHAR: { Mnemonic = "UNICODE_NOCHAR"; break; }

		case WM_IME_STARTCOMPOSITION: { Mnemonic = "WM_IME_STARTCOMPOSITION"; break; }
		case WM_IME_ENDCOMPOSITION: { Mnemonic = "WM_IME_ENDCOMPOSITION"; break; }
		case WM_IME_COMPOSITION: { Mnemonic = "WM_IME_COMPOSITION"; break; }

		case WM_INITDIALOG: { Mnemonic = "WM_INITDIALOG"; break; }
		case WM_COMMAND: { Mnemonic = "WM_COMMAND"; break; }
		case WM_SYSCOMMAND: { Mnemonic = "WM_SYSCOMMAND"; break; }
		case WM_TIMER: { Mnemonic = "WM_TIMER"; break; }
		case WM_HSCROLL: { Mnemonic = "WM_HSCROLL"; break; }
		case WM_VSCROLL: { Mnemonic = "WM_VSCROLL"; break; }
		case WM_INITMENU: { Mnemonic = "WM_INITMENU"; break; }
		case WM_INITMENUPOPUP: { Mnemonic = "WM_INITMENUPOPUP"; break; }

		case WM_MENUSELECT: { Mnemonic = "WM_MENUSELECT"; break; }
		case WM_MENUCHAR: { Mnemonic = "WM_MENUCHAR"; break; }
		case WM_ENTERIDLE: { Mnemonic = "WM_ENTERIDLE"; break; }

		case WM_MENURBUTTONUP: { Mnemonic = "WM_MENURBUTTONUP"; break; }
		case WM_MENUDRAG: { Mnemonic = "WM_MENUDRAG"; break; }
		case WM_MENUGETOBJECT: { Mnemonic = "WM_MENUGETOBJECT"; break; }
		case WM_UNINITMENUPOPUP: { Mnemonic = "WM_UNINITMENUPOPUP"; break; }
		case WM_MENUCOMMAND: { Mnemonic = "WM_MENUCOMMAND"; break; }

		case WM_CHANGEUISTATE: { Mnemonic = "WM_CHANGEUISTATE"; break; }
		case WM_UPDATEUISTATE: { Mnemonic = "WM_UPDATEUISTATE"; break; }
		case WM_QUERYUISTATE: { Mnemonic = "WM_QUERYUISTATE"; break; }

		case WM_CTLCOLORMSGBOX: { Mnemonic = "WM_CTLCOLORMSGBOX"; break; }
		case WM_CTLCOLOREDIT: { Mnemonic = "WM_CTLCOLOREDIT"; break; }
		case WM_CTLCOLORLISTBOX: { Mnemonic = "WM_CTLCOLORLISTBOX"; break; }
		case WM_CTLCOLORBTN: { Mnemonic = "WM_CTLCOLORBTN"; break; }
		case WM_CTLCOLORDLG: { Mnemonic = "WM_CTLCOLORDLG"; break; }
		case WM_CTLCOLORSCROLLBAR: { Mnemonic = "WM_CTLCOLORSCROLLBAR"; break; }
		case WM_CTLCOLORSTATIC: { Mnemonic = "WM_CTLCOLORSTATIC"; break; }

		case WM_MOUSEMOVE: { Mnemonic = "WM_MOUSEMOVE"; break; }
		case WM_LBUTTONDOWN: { Mnemonic = "WM_LBUTTONDOWN"; break; }
		case WM_LBUTTONUP: { Mnemonic = "WM_LBUTTONUP"; break; }
		case WM_LBUTTONDBLCLK: { Mnemonic = "WM_LBUTTONDBLCLK"; break; }
		case WM_RBUTTONDOWN: { Mnemonic = "WM_RBUTTONDOWN"; break; }
		case WM_RBUTTONUP: { Mnemonic = "WM_RBUTTONUP"; break; }
		case WM_RBUTTONDBLCLK: { Mnemonic = "WM_RBUTTONDBLCLK"; break; }
		case WM_MBUTTONDOWN: { Mnemonic = "WM_MBUTTONDOWN"; break; }
		case WM_MBUTTONUP: { Mnemonic = "WM_MBUTTONUP"; break; }
		case WM_MBUTTONDBLCLK: { Mnemonic = "WM_MBUTTONDBLCLK"; break; }
		case WM_MOUSEWHEEL: { Mnemonic = "WM_MOUSEWHEEL"; break; }
		case WM_XBUTTONDOWN: { Mnemonic = "WM_XBUTTONDOWN"; break; }
		case WM_XBUTTONUP: { Mnemonic = "WM_XBUTTONUP"; break; }
		case WM_XBUTTONDBLCLK: { Mnemonic = "WM_XBUTTONDBLCLK"; break; }

		case WM_PARENTNOTIFY: { Mnemonic = "WM_PARENTNOTIFY"; break; }
		case WM_ENTERMENULOOP: { Mnemonic = "WM_ENTERMENULOOP"; break; }
		case WM_EXITMENULOOP: { Mnemonic = "WM_EXITMENULOOP"; break; }
		case WM_NEXTMENU: { Mnemonic = "WM_NEXTMENU"; break; }
		case WM_SIZING: { Mnemonic = "WM_SIZING"; break; }
		case WM_CAPTURECHANGED: { Mnemonic = "WM_CAPTURECHANGED"; break; }
		case WM_MOVING: { Mnemonic = "WM_MOVING"; break; }

		case WM_POWERBROADCAST: { Mnemonic = "WM_POWERBROADCAST"; break; }

		case WM_DEVICECHANGE: { Mnemonic = "WM_DEVICECHANGE"; break; }

		case WM_MDICREATE: { Mnemonic = "WM_MDICREATE"; break; }
		case WM_MDIDESTROY: { Mnemonic = "WM_MDIDESTROY"; break; }
		case WM_MDIACTIVATE: { Mnemonic = "WM_MDIACTIVATE"; break; }
		case WM_MDIRESTORE: { Mnemonic = "WM_MDIRESTORE"; break; }
		case WM_MDINEXT: { Mnemonic = "WM_MDINEXT"; break; }
		case WM_MDIMAXIMIZE: { Mnemonic = "WM_MDIMAXIMIZE"; break; }
		case WM_MDITILE: { Mnemonic = "WM_MDITILE"; break; }
		case WM_MDICASCADE: { Mnemonic = "WM_MDICASCADE"; break; }
		case WM_MDIICONARRANGE: { Mnemonic = "WM_MDIICONARRANGE"; break; }
		case WM_MDIGETACTIVE: { Mnemonic = "WM_MDIGETACTIVE"; break; }

		case WM_MDISETMENU: { Mnemonic = "WM_MDISETMENU"; break; }
		case WM_ENTERSIZEMOVE: { Mnemonic = "WM_ENTERSIZEMOVE"; break; }
		case WM_EXITSIZEMOVE: { Mnemonic = "WM_EXITSIZEMOVE"; break; }
		case WM_DROPFILES: { Mnemonic = "WM_DROPFILES"; break; }
		case WM_MDIREFRESHMENU: { Mnemonic = "WM_MDIREFRESHMENU"; break; }

		case WM_IME_SETCONTEXT: { Mnemonic = "WM_IME_SETCONTEXT"; break; }
		case WM_IME_NOTIFY: { Mnemonic = "WM_IME_NOTIFY"; break; }
		case WM_IME_CONTROL: { Mnemonic = "WM_IME_CONTROL"; break; }
		case WM_IME_COMPOSITIONFULL: { Mnemonic = "WM_IME_COMPOSITIONFULL"; break; }
		case WM_IME_SELECT: { Mnemonic = "WM_IME_SELECT"; break; }
		case WM_IME_CHAR: { Mnemonic = "WM_IME_CHAR"; break; }
		case WM_IME_REQUEST: { Mnemonic = "WM_IME_REQUEST"; break; }
		case WM_IME_KEYDOWN: { Mnemonic = "WM_IME_KEYDOWN"; break; }
		case WM_IME_KEYUP: { Mnemonic = "WM_IME_KEYUP"; break; }

		case WM_MOUSEHOVER: { Mnemonic = "WM_MOUSEHOVER"; break; }
		case WM_MOUSELEAVE: { Mnemonic = "WM_MOUSELEAVE"; break; }
		case WM_NCMOUSEHOVER: { Mnemonic = "WM_NCMOUSEHOVER"; break; }
		case WM_NCMOUSELEAVE: { Mnemonic = "WM_NCMOUSELEAVE"; break; }
		case WM_WTSSESSION_CHANGE: { Mnemonic = "WM_WTSSESSION_CHANGE"; break; }

		case WM_TABLET_FIRST: { Mnemonic = "WM_TABLET_FIRST"; break; }
		case WM_TABLET_LAST: { Mnemonic = "WM_TABLET_LAST"; break; }

		case WM_CUT: { Mnemonic = "WM_CUT"; break; }
		case WM_COPY: { Mnemonic = "WM_COPY"; break; }
		case WM_PASTE: { Mnemonic = "WM_PASTE"; break; }
		case WM_CLEAR: { Mnemonic = "WM_CLEAR"; break; }
		case WM_UNDO: { Mnemonic = "WM_UNDO"; break; }
		case WM_RENDERFORMAT: { Mnemonic = "WM_RENDERFORMAT"; break; }
		case WM_RENDERALLFORMATS: { Mnemonic = "WM_RENDERALLFORMATS"; break; }
		case WM_DESTROYCLIPBOARD: { Mnemonic = "WM_DESTROYCLIPBOARD"; break; }
		case WM_DRAWCLIPBOARD: { Mnemonic = "WM_DRAWCLIPBOARD"; break; }
		case WM_PAINTCLIPBOARD: { Mnemonic = "WM_PAINTCLIPBOARD"; break; }
		case WM_VSCROLLCLIPBOARD: { Mnemonic = "WM_VSCROLLCLIPBOARD"; break; }
		case WM_SIZECLIPBOARD: { Mnemonic = "WM_SIZECLIPBOARD"; break; }
		case WM_ASKCBFORMATNAME: { Mnemonic = "WM_ASKCBFORMATNAME"; break; }
		case WM_CHANGECBCHAIN: { Mnemonic = "WM_CHANGECBCHAIN"; break; }
		case WM_HSCROLLCLIPBOARD: { Mnemonic = "WM_HSCROLLCLIPBOARD"; break; }
		case WM_QUERYNEWPALETTE: { Mnemonic = "WM_QUERYNEWPALETTE"; break; }
		case WM_PALETTEISCHANGING: { Mnemonic = "WM_PALETTEISCHANGING"; break; }
		case WM_PALETTECHANGED: { Mnemonic = "WM_PALETTECHANGED"; break; }
		case WM_HOTKEY: { Mnemonic = "WM_HOTKEY"; break; }

		case WM_PRINT: { Mnemonic = "WM_PRINT"; break; }
		case WM_PRINTCLIENT: { Mnemonic = "WM_PRINTCLIENT"; break; }

		case WM_APPCOMMAND: { Mnemonic = "WM_APPCOMMAND"; break; }

		case WM_THEMECHANGED: { Mnemonic = "WM_THEMECHANGED"; break; }

		case WM_CLIPBOARDUPDATE: { Mnemonic = "WM_CLIPBOARDUPDATE"; break; }

		case EM_GETSEL: { Mnemonic = "EM_GETSEL"; break; }
		case EM_SETSEL: { Mnemonic = "EM_SETSEL"; break; }
		case EM_GETRECT: { Mnemonic = "EM_GETRECT"; break; }
		case EM_SETRECT: { Mnemonic = "EM_SETRECT"; break; }
		case EM_SETRECTNP: { Mnemonic = "EM_SETRECTNP"; break; }
		case EM_SCROLL: { Mnemonic = "EM_SCROLL"; break; }
		case EM_LINESCROLL: { Mnemonic = "EM_LINESCROLL"; break; }
		case EM_SCROLLCARET: { Mnemonic = "EM_SCROLLCARET"; break; }
		case EM_GETMODIFY: { Mnemonic = "EM_GETMODIFY"; break; }
		case EM_SETMODIFY: { Mnemonic = "EM_SETMODIFY"; break; }
		case EM_GETLINECOUNT: { Mnemonic = "EM_GETLINECOUNT"; break; }
		case EM_LINEINDEX: { Mnemonic = "EM_LINEINDEX"; break; }
		case EM_SETHANDLE: { Mnemonic = "EM_SETHANDLE"; break; }
		case EM_GETHANDLE: { Mnemonic = "EM_GETHANDLE"; break; }
		case EM_GETTHUMB: { Mnemonic = "EM_GETTHUMB"; break; }
		case EM_LINELENGTH: { Mnemonic = "EM_LINELENGTH"; break; }
		case EM_REPLACESEL: { Mnemonic = "EM_REPLACESEL"; break; }
		case EM_GETLINE: { Mnemonic = "EM_GETLINE"; break; }
		case EM_CANUNDO: { Mnemonic = "EM_CANUNDO"; break; }
		case EM_UNDO: { Mnemonic = "EM_UNDO"; break; }
		case EM_FMTLINES: { Mnemonic = "EM_FMTLINES"; break; }
		case EM_LINEFROMCHAR: { Mnemonic = "EM_LINEFROMCHAR"; break; }
		case EM_SETTABSTOPS: { Mnemonic = "EM_SETTABSTOPS"; break; }
		case EM_SETPASSWORDCHAR: { Mnemonic = "EM_SETPASSWORDCHAR"; break; }
		case EM_EMPTYUNDOBUFFER: { Mnemonic = "EM_EMPTYUNDOBUFFER"; break; }
		case EM_GETFIRSTVISIBLELINE: { Mnemonic = "EM_GETFIRSTVISIBLELINE"; break; }
		case EM_SETREADONLY: { Mnemonic = "EM_SETREADONLY"; break; }
		case EM_SETWORDBREAKPROC: { Mnemonic = "EM_SETWORDBREAKPROC"; break; }
		case EM_GETWORDBREAKPROC: { Mnemonic = "EM_GETWORDBREAKPROC"; break; }
		case EM_GETPASSWORDCHAR: { Mnemonic = "EM_GETPASSWORDCHAR"; break; }
		case EM_SETMARGINS: { Mnemonic = "EM_SETMARGINS"; break; }
		case EM_GETMARGINS: { Mnemonic = "EM_GETMARGINS"; break; }
		case EM_SETLIMITTEXT: { Mnemonic = "EM_SETLIMITTEXT"; break; }
		case EM_GETLIMITTEXT: { Mnemonic = "EM_GETLIMITTEXT"; break; }
		case EM_POSFROMCHAR: { Mnemonic = "EM_POSFROMCHAR"; break; }
		case EM_CHARFROMPOS: { Mnemonic = "EM_CHARFROMPOS"; break; }
		case EM_SETIMESTATUS: { Mnemonic = "EM_SETIMESTATUS"; break; }
		case EM_GETIMESTATUS: { Mnemonic = "EM_GETIMESTATUS"; break; }
	}

	if (Mnemonic) {
		error("Window Message Mnemonic = ", Mnemonic);
	}
	else {
		error_hexadecimal("Window Message Mnemonic is unknown. Message = ", WindowMessage);
	}
}
