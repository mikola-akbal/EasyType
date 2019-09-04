#include "..\..\common\framework.h"

#include "..\..\common\generic.h"
#include "..\errors\errors.h"
#include "..\strings\strings.h"
#include "window.functions.h"

#include <stdio.h>



static
bool
initialized = false;

static
HFONT
standard_font = null;

#pragma comment(lib, "comctl32.lib")

proc
windows_initialize(){
	if(initialized) return;

	INITCOMMONCONTROLSEX structure;
	structure.dwSize = sizeof(INITCOMMONCONTROLSEX);
	structure.dwICC = ICC_PROGRESS_CLASS;

	if(!InitCommonControlsEx(&structure)){
		error_last();
		error("windows_initialize() - error in InitCommonControlsEx()");
	}

	standard_font = CreateFontW(0, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Courier New");
	if(!standard_font){
		error_last();
		error("windows_initialize() - error in CreateFontW()");
	}

	initialized = true;
}

proc
windows_release(){
	if(!initialized) return;

	if(standard_font){
		if(!DeleteObject(standard_font)){
			error_last();
			error("windows_release() - error in DeleteObject()");
		}

		standard_font = null;
	}

	initialized = false;
}

bool
window_set_position(HWND window, const uint32 x, const uint32 y){
	if(!SetWindowPos(window, HWND(0), x, y, 0, 0, SWP_NOOWNERZORDER | SWP_NOSIZE)){
		error_last();
		error("set_window_position() - error in SetWindowPos()");
		return false;
	}

	return true;
}

bool
window_set_size(HWND window, const uint32 width, const uint32 height){
	if(!SetWindowPos(window, HWND(0), 0, 0, width, height, SWP_NOOWNERZORDER | SWP_NOMOVE)){
		error_last();
		error("set_window_size() - error in SetWindowPos()");
		return false;
	}

	return true;
}

bool
window_set_position_and_size(HWND window, const uint32 x, const uint32 y, const uint32 width, const uint32 height){
	if(!SetWindowPos(window, HWND(0), x, y, width, height, SWP_NOOWNERZORDER)){
		error_last();
		error("set_window_position_and_size() - error in SetWindowPos()");
		return false;
	}

	return true;
}

bool
get_screen_rectangle(RECT * rectangle){
	HWND screen = GetDesktopWindow();
	if(!screen){
		error_last();
		error("get_screen_rectangle() - error in GetDesktopWindow()");
		return false;
	}

	if(!GetWindowRect(screen, rectangle)){
		error_last();
		error("get_screen_rectangle() - error in GetWindowRect()");
		return false;
	}

	return true;
}

bool
get_client_rectangle(const HWND window, RECT * rectangle){
	if(!GetClientRect(window, rectangle)){
		error_last();
		error("get_client_rectangle() - error in GetClientRect()");
		return false;
	}

	return true;
}

bool
get_window_rectangle(const HWND window, RECT * rectangle){
	if(!GetWindowRect(window, rectangle)){
		error_last();
		error("get_window_rectangle() - error in GetWindowRect()");
		return false;
	}

	return true;
}

bool
get_window_normal_placement(const HWND window, RECT * rectangle){
	WINDOWPLACEMENT structure;
	structure.length = sizeof(WINDOWPLACEMENT);

	if(!GetWindowPlacement(window, &structure)){
		error_last();
		error("get_window_normal_placement() - error in GetWindowPlacement()");
		return false;
	}

	rectangle->top = structure.rcNormalPosition.top;
	rectangle->bottom = structure.rcNormalPosition.bottom;
	rectangle->left = structure.rcNormalPosition.left;
	rectangle->right = structure.rcNormalPosition.right;

	return true;
}

bool
window_screen_center(HWND window){
	RECT screen_rectangle;
	if(!get_screen_rectangle(&screen_rectangle)) return false;

	RECT window_rectangle;
	if(!get_window_rectangle(window, &window_rectangle)) return false;

	uint32 x = (screen_rectangle.right - screen_rectangle.left) / 2 - (window_rectangle.right - window_rectangle.left) / 2;
	uint32 y = (screen_rectangle.bottom - screen_rectangle.top) / 2 - (window_rectangle.bottom - window_rectangle.top) / 2;

	if(!window_set_position(window, x, y)) return false;

	return true;
}

HWND
create_static(HINSTANCE instance_handle, const HWND parent, const wchar_t * text){
	HWND result = CreateWindow(L"STATIC", text, WS_CHILD, 0, 0, 0, 0, parent, nullptr, instance_handle, nullptr);
	if(!result){
		error_last();
		error("create_static() - error in CreateWindow()");
		return null;
	}

	return result;
}

HWND
create_button(HINSTANCE instance_handle, const HWND parent, const wchar_t * text, const uint16 id){
	HWND result = CreateWindow(L"BUTTON", text, WS_CHILD | BS_FLAT, 0, 0, 0, 0, parent, (HMENU)id, instance_handle, nullptr);
	if(!result){
		error_last();
		error("create_button() - error in CreateWindow()");
		return null;
	}

	return result;
}

HWND
create_progress(HINSTANCE instance_handle, const HWND parent){
	HWND result = CreateWindow(PROGRESS_CLASS, L"", WS_CHILD, 0, 0, 0, 0, parent, nullptr, instance_handle, nullptr);
	if(!result){
		error_last();
		error("create_progress() - error in CreateWindow()");
		return null;
	}

	return result;
}

HWND
create_window(HINSTANCE instance_handle, const wchar_t * class_name, const wchar_t * text, uint32 style){
	HWND result = CreateWindow(class_name, text, style, 0, 0, 0, 0, nullptr, nullptr, instance_handle, nullptr);
	if(!result){
		error_last();
		error("create_window() - error in CreateWindow()");
		return null;
	}

	return result;
}

static
BOOL
CALLBACK
set_standard_font(HWND child, LPARAM lParam){
	if(standard_font){
		SendMessageW(child, WM_SETFONT, (WPARAM)standard_font, TRUE);
	}

	return TRUE;
}

bool
window_set_standard_font(HWND window){
	if(!EnumChildWindows(window, set_standard_font, 0)){
		/* There are no child windows */
		if(GetLastError() == 0) return true;

		error_last();
		error("window_set_standard_font() - error in EnumChildWindows()");
		return false;
	}

	return true;
}

bool
window_show(HWND window, int show){
	ShowWindow(window, show);

	if(!UpdateWindow(window)){
		error_last();
		error("window_show() - error in UpdateWindow()");
		return false;
	}

	return true;
}

bool
window_close(HWND window){
	LRESULT result = SendMessageW(window, WM_CLOSE, 0, 0);
	if(!result) return true;
	return false;
}

bool
combo_box_clear(HWND combo_box){
	SendMessageW(combo_box, CB_RESETCONTENT, 0, 0);
	return true;
}

bool
combo_box_add(HWND combo_box, const wchar_t * string, const uint32 value){
	LRESULT index = SendMessageW(combo_box, CB_ADDSTRING, 0, (LPARAM)string);
	if(index == CB_ERR){
		error("combo_box_add() - error in SendMessageW(CB_ADDSTRING)");
		return false;
	}

	LRESULT result = SendMessageW(combo_box, CB_SETITEMDATA, (WPARAM)index, (LPARAM)value);
	if(result == CB_ERR){
		error("combo_box_add() - error in SendMessageW(CB_SETITEMDATA)");
		return false;
	}

	return true;
}

bool
combo_box_count(HWND combo_box, uint32 * count){
	LRESULT result = SendMessageW(combo_box, CB_GETCOUNT, 0, 0);
	if(result == CB_ERR){
		error("combo_box_count() - error in SendMessageW(CB_GETCOUNT)");
		return false;
	}

	*count = (uint32)result;
	return true;
}

static
bool
combo_box_get_value(HWND combo_box, const uint32 index, uint32 * value){
	LRESULT result = SendMessageW(combo_box, CB_GETITEMDATA, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_get_value() - error in SendMessageW(CB_GETITEMDATA)");
		return false;
	}

	*value = (uint32)result;
	return true;
}

bool
combo_box_get_current_value(HWND combo_box, uint32 * value){
	int32 index = combo_box_get_current_index(combo_box);
	if(index < 0) return false;

	if(!combo_box_get_value(combo_box, index, value)) { error("combo_box_get_current_value() - error in combo_box_get_value()"); return false; }

	return true;
}

bool
combo_box_set_current_value(HWND combo_box, const uint32 value){
	uint32 count;
	if(!combo_box_count(combo_box, &count)) { error("combo_box_set_current_value() - error in combo_box_count()"); return false; }

	for(uint32 index = 0; index < count; index++){
		uint32 current_value;
		if(!combo_box_get_value(combo_box, index, &current_value)) { error("combo_box_set_current_value() - error in combo_box_get_value()"); return false; }

		if(current_value == value){
			if(!combo_box_set_current_index(combo_box, index)) { error("combo_box_set_current_value() - error in combo_box_set_current_index()"); return false; }
			break;
		}
	}

	return true;
}

bool
combo_box_get_current_string(HWND combo_box, wchar_t * string, const uint string_buffer_length){
	int32 index = combo_box_get_current_index(combo_box);
	if(index < 0) return false;

	LRESULT result = SendMessageW(combo_box, CB_GETLBTEXTLEN, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_get_current_string() - error in SendMessageW(CB_GETLBTEXTLEN)");
		return false;
	}

	if(string_buffer_length < (uint)(result + 1)){
		error("combo_box_get_current_string() - string buffer is not enough");
		return false;
	}

	result = SendMessageW(combo_box, CB_GETLBTEXT, (WPARAM)index, (LPARAM)string);
	if(result == CB_ERR){
		error("combo_box_get_current_string() - error in SendMessageW(CB_GETLBTEXT)");
		return false;
	}

	string[string_buffer_length - 1] = 0;

	return true;
}

bool
combo_box_set_current_string(HWND combo_box, const wchar_t * string){
	LRESULT index = SendMessageW(combo_box, CB_FINDSTRINGEXACT, (WPARAM)(-1), (LPARAM)string);
	if(index == CB_ERR){
		error(L"combo_box_set_current_string() - error in SendMessageW(CB_FINDSTRINGEXACT) - can not find specified string. string = \"", string, L"\"");
		return false;
	}

	if(!combo_box_set_current_index(combo_box, (int32)index)) { error("combo_box_set_current_string() - error in combo_box_set_current_index()"); return false; }

	return true;
}

int32
combo_box_get_current_index(HWND combo_box){
	return (int32)SendMessageW(combo_box, CB_GETCURSEL, 0, 0);
}

bool
combo_box_set_current_index(HWND combo_box, const int32 index){
	LRESULT result = SendMessageW(combo_box, CB_SETCURSEL, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_set_current_index() - error in SendMessageW(CB_SETCURSEL)");
		return false;
	}

	return true;
}

bool
combo_box_remove_value(HWND combo_box, const uint32 value){
	uint32 count;
	if(!combo_box_count(combo_box, &count)) { error("combo_box_remove_value() - error in combo_box_count()"); return false; }

	for(uint32 index = 0; index < count; index++){
		uint32 current_value;
		if(!combo_box_get_value(combo_box, index, &current_value)) { error("combo_box_remove_value() - error in combo_box_get_value()"); return false; }

		if(current_value == value){
			LRESULT result = SendMessageW(combo_box, CB_DELETESTRING, (WPARAM)index, 0);
			if(result == CB_ERR){
				error("combo_box_remove_value() - error in SendMessageW(CB_DELETESTRING)");
				return false;
			}

			break;
		}
	}

	return true;
}

bool
list_box_clear(HWND list_box){
	SendMessageW(list_box, LB_RESETCONTENT, 0, 0);
	return true;
}

bool
list_box_add(HWND list_box, const wchar_t * string, const uint32 value){
	LRESULT index = SendMessageW(list_box, LB_ADDSTRING, 0, (LPARAM)string);
	if(index == LB_ERR || index == LB_ERRSPACE){
		error("list_box_add() - error in SendMessageW(LB_ADDSTRING)");
		return false;
	}

	LRESULT result = SendMessageW(list_box, LB_SETITEMDATA, (WPARAM)index, (LPARAM)value);
	if(result == LB_ERR){
		error("list_box_add() - error in SendMessageW(LB_SETITEMDATA)");
		return false;
	}

	return true;
}

bool
list_box_remove_index(HWND list_box, const uint32 index){
	LRESULT result = SendMessageW(list_box, LB_DELETESTRING, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_remove_index() - error in SendMessageW(LB_DELETESTRING)");
		return false;
	}

	return true;
}

int32
list_box_get_current_index(HWND list_box){
	return (int32)SendMessageW(list_box, LB_GETCURSEL, 0, 0);
}

bool
list_box_set_current_index(HWND list_box, const int32 index){
	LRESULT result = SendMessageW(list_box, LB_SETCURSEL, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_set_current_index() - error in SendMessageW(LB_SETCURSEL)");
		return false;
	}

	return true;
}

static
bool
list_box_get_value(HWND list_box, const uint32 index, uint32 * value){
	LRESULT result = SendMessageW(list_box, LB_GETITEMDATA, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_get_value() - error in SendMessageW(LB_GETITEMDATA)");
		return false;
	}

	*value = (uint32)result;
	return true;
}

bool
list_box_get_current_value(HWND list_box, uint32 * value){
	int32 index = list_box_get_current_index(list_box);
	if(index < 0) return false;

	if(!list_box_get_value(list_box, index, value)) { error("list_box_get_current_value() - error in list_box_get_value()"); return false; }

	return true;
}

bool
list_box_get_current_string(HWND list_box, wchar_t * string, const uint string_buffer_length){
	int32 index = list_box_get_current_index(list_box);
	if(index < 0) return false;

	LRESULT result = SendMessageW(list_box, LB_GETTEXTLEN, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_get_current_string() - error in SendMessageW(LB_GETTEXTLEN)");
		return false;
	}

	if(string_buffer_length < (uint)(result + 1)){
		error("list_box_get_current_string() - string buffer is not enough");
		return false;
	}

	result = SendMessageW(list_box, LB_GETTEXT, (WPARAM)index, (LPARAM)string);
	if(result == LB_ERR){
		error("list_box_get_current_string() - error in SendMessageW(LB_GETTEXT)");
		return false;
	}

	string[string_buffer_length - 1] = 0;

	return true;
}

bool
list_box_count(HWND list_box, uint32 * count){
	LRESULT result = SendMessageW(list_box, LB_GETCOUNT, 0, 0);
	if(result == LB_ERR){
		error("list_box_count() - error in SendMessageW(LB_GETCOUNT)");
		return false;
	}

	*count = (uint32)result;
	return true;
}

bool
window_get_text(HWND window, wchar_t * buffer, const uint buffer_length){
	if(buffer_length == 0) return false;

	LRESULT result = SendMessageW(window, WM_GETTEXT, (WPARAM)buffer_length, (LPARAM)buffer);
	if(result < 0){
		error("window_get_text() - error in SendMessageW(WM_GETTEXT)");
		return false;
	}

	buffer[buffer_length - 1] = 0;

	return true;
}

bool
window_set_text(HWND window, const wchar_t * string){
	LRESULT result = SendMessageW(window, WM_SETTEXT, 0, (LPARAM)string);
	if(result == TRUE) return true;

	error("window_set_text() - error in SendMessageW(WM_SETTEXT)");
	return false;
}

proc
window_enable(HWND window, const bool state){
	EnableWindow(window, state);
}

proc
edit_set_text_limit(HWND edit, const uint32 limit){
	SendMessageW(edit, EM_SETLIMITTEXT, (WPARAM)limit, 0);
}

proc
debug_window_message(uint64 WindowHandle, uint64 Message, uint64 wParam, uint64 lParam) {
	const uint32 buffer_length = 500;
	char buffer[buffer_length];
	buffer[0] = 0;

	const uint32 WindowHandle0xBufferLength = 50;
	char WindowHandle0xBuffer[WindowHandle0xBufferLength];

	snprintf(WindowHandle0xBuffer, WindowHandle0xBufferLength, "0x%llX", WindowHandle);
	WindowHandle0xBuffer[WindowHandle0xBufferLength - 1] = 0;

	const uint32 Message0xBufferLength = 50;
	char Message0xBuffer[Message0xBufferLength];

	snprintf(Message0xBuffer, Message0xBufferLength, "0x%llX", Message);
	Message0xBuffer[Message0xBufferLength - 1] = 0;

	const uint32 wParam0xBufferLength = 50;
	char wParam0xBuffer[wParam0xBufferLength];

	snprintf(wParam0xBuffer, wParam0xBufferLength, "0x%llX", wParam);
	wParam0xBuffer[wParam0xBufferLength - 1] = 0;

	const uint32 lParam0xBufferLength = 50;
	char lParam0xBuffer[lParam0xBufferLength];

	snprintf(lParam0xBuffer, lParam0xBufferLength, "0x%llX", lParam);
	lParam0xBuffer[lParam0xBufferLength - 1] = 0;

	char_append(buffer, buffer_length, "Window Message: HWND = ");
	char_append(buffer, buffer_length, WindowHandle0xBuffer);

	if (Message != WM_GETTEXT) {
		const uint32 wchar_t_buffer_length = 200;
		wchar_t wchar_t_buffer[wchar_t_buffer_length];
		const uint32 char_buffer_length = 200;
		char char_buffer[char_buffer_length];

		if (window_get_text((HWND)WindowHandle, wchar_t_buffer, wchar_t_buffer_length)) {
			wchar_t_buffer[wchar_t_buffer_length - 1] = 0;
			convert_wchar_t_to_char(wchar_t_buffer, char_buffer, char_buffer_length);

			char_append(buffer, buffer_length, "; Window Text = ");
			char_append(buffer, buffer_length, char_buffer);
		}
	}

	char * MessageText = null;

	const uint32 wParamBufferLength = 400;
	char wParamBuffer[wParamBufferLength];
	wParamBuffer[0] = 0;

	const uint32 lParamBufferLength = 400;
	char lParamBuffer[lParamBufferLength];
	lParamBuffer[0] = 0;

	switch (Message) {
		case WM_NULL: { MessageText = "WM_NULL"; break; }
		case WM_CREATE: { MessageText = "WM_CREATE"; break; }
		case WM_DESTROY: { MessageText = "WM_DESTROY"; break; }
		case WM_MOVE: { MessageText = "WM_MOVE"; break; }
		case WM_SIZE: { MessageText = "WM_SIZE"; break; }
		case WM_ACTIVATE: { MessageText = "WM_ACTIVATE"; break; }

		case WM_SETFOCUS: { MessageText = "WM_SETFOCUS"; break; }
		case WM_KILLFOCUS: { MessageText = "WM_KILLFOCUS"; break; }
		case WM_ENABLE: { MessageText = "WM_ENABLE"; break; }
		case WM_SETREDRAW: { MessageText = "WM_SETREDRAW"; break; }
		case WM_SETTEXT: { MessageText = "WM_SETTEXT"; break; }
		case WM_GETTEXT: { MessageText = "WM_GETTEXT"; break; }
		case WM_GETTEXTLENGTH: { MessageText = "WM_GETTEXTLENGTH"; break; }
		case WM_PAINT: { MessageText = "WM_PAINT"; break; }
		case WM_CLOSE: { MessageText = "WM_CLOSE"; break; }

		case WM_QUERYENDSESSION: { MessageText = "WM_QUERYENDSESSION"; break; }
		case WM_QUERYOPEN: { MessageText = "WM_QUERYOPEN"; break; }
		case WM_ENDSESSION: { MessageText = "WM_ENDSESSION"; break; }

		case WM_QUIT: { MessageText = "WM_QUIT"; break; }
		case WM_ERASEBKGND: { MessageText = "WM_ERASEBKGND"; break; }
		case WM_SYSCOLORCHANGE: { MessageText = "WM_SYSCOLORCHANGE"; break; }
		case WM_SHOWWINDOW: { MessageText = "WM_SHOWWINDOW"; break; }
		case WM_WININICHANGE: { MessageText = "WM_WININICHANGE"; break; }

		case WM_DEVMODECHANGE: { MessageText = "WM_DEVMODECHANGE"; break; }

		case WM_ACTIVATEAPP:
		{
			MessageText = "WM_ACTIVATEAPP";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Window is being activated");
				char_append(lParamBuffer, lParamBufferLength, "Id of the thread that owns the window being DEactivated = ");
				char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Window is being DEactivated");
				char_append(lParamBuffer, lParamBufferLength, "Id of the thread that owns the window being activated = ");
				char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);
			}

			break;
		}

		case WM_FONTCHANGE: { MessageText = "WM_FONTCHANGE"; break; }
		case WM_TIMECHANGE: { MessageText = "WM_TIMECHANGE"; break; }
		case WM_CANCELMODE: { MessageText = "WM_CANCELMODE"; break; }
		case WM_SETCURSOR: { MessageText = "WM_SETCURSOR"; break; }
		case WM_MOUSEACTIVATE: { MessageText = "WM_MOUSEACTIVATE"; break; }
		case WM_CHILDACTIVATE: { MessageText = "WM_CHILDACTIVATE"; break; }
		case WM_QUEUESYNC: { MessageText = "WM_QUEUESYNC"; break; }
		case WM_GETMINMAXINFO: { MessageText = "WM_GETMINMAXINFO"; break; }

		case WM_PAINTICON: { MessageText = "WM_PAINTICON"; break; }
		case WM_ICONERASEBKGND: { MessageText = "WM_ICONERASEBKGND"; break; }
		case WM_NEXTDLGCTL: { MessageText = "WM_NEXTDLGCTL"; break; }
		case WM_SPOOLERSTATUS: { MessageText = "WM_SPOOLERSTATUS"; break; }
		case WM_DRAWITEM: { MessageText = "WM_DRAWITEM"; break; }
		case WM_MEASUREITEM: { MessageText = "WM_MEASUREITEM"; break; }
		case WM_DELETEITEM: { MessageText = "WM_DELETEITEM"; break; }
		case WM_VKEYTOITEM: { MessageText = "WM_VKEYTOITEM"; break; }
		case WM_CHARTOITEM: { MessageText = "WM_CHARTOITEM"; break; }
		case WM_SETFONT: { MessageText = "WM_SETFONT"; break; }
		case WM_GETFONT: { MessageText = "WM_GETFONT"; break; }
		case WM_SETHOTKEY: { MessageText = "WM_SETHOTKEY"; break; }
		case WM_GETHOTKEY: { MessageText = "WM_GETHOTKEY"; break; }
		case WM_QUERYDRAGICON: { MessageText = "WM_QUERYDRAGICON"; break; }
		case WM_COMPAREITEM: { MessageText = "WM_COMPAREITEM"; break; }

		case WM_GETOBJECT: { MessageText = "WM_GETOBJECT"; break; }

		case WM_COMPACTING: { MessageText = "WM_COMPACTING"; break; }
		case WM_COMMNOTIFY: { MessageText = "WM_COMMNOTIFY"; break; }
		case WM_WINDOWPOSCHANGING: { MessageText = "WM_WINDOWPOSCHANGING"; break; }
		case WM_WINDOWPOSCHANGED: { MessageText = "WM_WINDOWPOSCHANGED"; break; }

		case WM_POWER: { MessageText = "WM_POWER"; break; }

		case WM_COPYDATA: { MessageText = "WM_COPYDATA"; break; }
		case WM_CANCELJOURNAL: { MessageText = "WM_CANCELJOURNAL"; break; }

		case WM_NOTIFY: { MessageText = "WM_NOTIFY"; break; }
		case WM_INPUTLANGCHANGEREQUEST: { MessageText = "WM_INPUTLANGCHANGEREQUEST"; break; }
		case WM_INPUTLANGCHANGE: { MessageText = "WM_INPUTLANGCHANGE"; break; }
		case WM_TCARD: { MessageText = "WM_TCARD"; break; }
		case WM_HELP: { MessageText = "WM_HELP"; break; }
		case WM_USERCHANGED: { MessageText = "WM_USERCHANGED"; break; }
		case WM_NOTIFYFORMAT: { MessageText = "WM_NOTIFYFORMAT"; break; }

		case WM_CONTEXTMENU: { MessageText = "WM_CONTEXTMENU"; break; }
		case WM_STYLECHANGING: { MessageText = "WM_STYLECHANGING"; break; }
		case WM_STYLECHANGED: { MessageText = "WM_STYLECHANGED"; break; }
		case WM_DISPLAYCHANGE: { MessageText = "WM_DISPLAYCHANGE"; break; }
		case WM_GETICON: { MessageText = "WM_GETICON"; break; }
		case WM_SETICON: { MessageText = "WM_SETICON"; break; }

		case WM_NCCREATE: { MessageText = "WM_NCCREATE"; break; }
		case WM_NCDESTROY: { MessageText = "WM_NCDESTROY"; break; }
		case WM_NCCALCSIZE: { MessageText = "WM_NCCALCSIZE"; break; }
		case WM_NCHITTEST: { MessageText = "WM_NCHITTEST"; break; }
		case WM_NCPAINT: { MessageText = "WM_NCPAINT"; break; }
		case WM_NCACTIVATE: { MessageText = "WM_NCACTIVATE"; break; }
		case WM_GETDLGCODE: { MessageText = "WM_GETDLGCODE"; break; }

		case WM_SYNCPAINT: { MessageText = "WM_SYNCPAINT"; break; }

		case WM_NCMOUSEMOVE: { MessageText = "WM_NCMOUSEMOVE"; break; }
		case WM_NCLBUTTONDOWN: { MessageText = "WM_NCLBUTTONDOWN"; break; }
		case WM_NCLBUTTONUP: { MessageText = "WM_NCLBUTTONUP"; break; }
		case WM_NCLBUTTONDBLCLK: { MessageText = "WM_NCLBUTTONDBLCLK"; break; }
		case WM_NCRBUTTONDOWN: { MessageText = "WM_NCRBUTTONDOWN"; break; }
		case WM_NCRBUTTONUP: { MessageText = "WM_NCRBUTTONUP"; break; }
		case WM_NCRBUTTONDBLCLK: { MessageText = "WM_NCRBUTTONDBLCLK"; break; }
		case WM_NCMBUTTONDOWN: { MessageText = "WM_NCMBUTTONDOWN"; break; }
		case WM_NCMBUTTONUP: { MessageText = "WM_NCMBUTTONUP"; break; }
		case WM_NCMBUTTONDBLCLK: { MessageText = "WM_NCMBUTTONDBLCLK"; break; }

		case WM_NCXBUTTONDOWN: { MessageText = "WM_NCXBUTTONDOWN"; break; }
		case WM_NCXBUTTONUP: { MessageText = "WM_NCXBUTTONUP"; break; }
		case WM_NCXBUTTONDBLCLK: { MessageText = "WM_NCXBUTTONDBLCLK"; break; }

		case WM_INPUT_DEVICE_CHANGE: { MessageText = "WM_INPUT_DEVICE_CHANGE"; break; }

		case WM_INPUT: { MessageText = "WM_INPUT"; break; }

		case WM_KEYDOWN: { MessageText = "WM_KEYDOWN"; break; }
		case WM_KEYUP: { MessageText = "WM_KEYUP"; break; }
		case WM_CHAR: { MessageText = "WM_CHAR"; break; }
		case WM_DEADCHAR: { MessageText = "WM_DEADCHAR"; break; }
		case WM_SYSKEYDOWN: { MessageText = "WM_SYSKEYDOWN"; break; }
		case WM_SYSKEYUP: { MessageText = "WM_SYSKEYUP"; break; }
		case WM_SYSCHAR: { MessageText = "WM_SYSCHAR"; break; }
		case WM_SYSDEADCHAR: { MessageText = "WM_SYSDEADCHAR"; break; }
		case WM_UNICHAR: { MessageText = "WM_UNICHAR"; break; }
		case UNICODE_NOCHAR: { MessageText = "UNICODE_NOCHAR"; break; }

		case WM_IME_STARTCOMPOSITION: { MessageText = "WM_IME_STARTCOMPOSITION"; break; }
		case WM_IME_ENDCOMPOSITION: { MessageText = "WM_IME_ENDCOMPOSITION"; break; }

		case WM_IME_COMPOSITION:
		{
			MessageText = "WM_IME_COMPOSITION";

			if (lParam & GCS_COMPATTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPATTR, ");
			}
			if (lParam & GCS_COMPCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPCLAUSE, ");
			}
			if (lParam & GCS_COMPREADSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADSTR, ");
			}
			if (lParam & GCS_COMPREADATTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADATTR, ");
			}
			if (lParam & GCS_COMPREADCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADCLAUSE, ");
			}
			if (lParam & GCS_COMPSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPSTR, ");
			}
			if (lParam & GCS_CURSORPOS) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_CURSORPOS, ");
			}
			if (lParam & GCS_DELTASTART) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_DELTASTART, ");
			}
			if (lParam & GCS_RESULTCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTCLAUSE, ");
			}
			if (lParam & GCS_RESULTREADCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTREADCLAUSE, ");
			}
			if (lParam & GCS_RESULTREADSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTREADSTR, ");
			}
			if (lParam & GCS_RESULTSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTSTR, ");
			}

			if (lParam & CS_INSERTCHAR) {
				char_append(lParamBuffer, lParamBufferLength, "CS_INSERTCHAR, ");
			}
			if (lParam & CS_NOMOVECARET) {
				char_append(lParamBuffer, lParamBufferLength, "CS_NOMOVECARET, ");
			}

			break;
		}

		case WM_INITDIALOG: { MessageText = "WM_INITDIALOG"; break; }
		case WM_COMMAND: { MessageText = "WM_COMMAND"; break; }
		case WM_SYSCOMMAND: { MessageText = "WM_SYSCOMMAND"; break; }
		case WM_TIMER: { MessageText = "WM_TIMER"; break; }
		case WM_HSCROLL: { MessageText = "WM_HSCROLL"; break; }
		case WM_VSCROLL: { MessageText = "WM_VSCROLL"; break; }
		case WM_INITMENU: { MessageText = "WM_INITMENU"; break; }
		case WM_INITMENUPOPUP: { MessageText = "WM_INITMENUPOPUP"; break; }

		case WM_MENUSELECT: { MessageText = "WM_MENUSELECT"; break; }
		case WM_MENUCHAR: { MessageText = "WM_MENUCHAR"; break; }
		case WM_ENTERIDLE: { MessageText = "WM_ENTERIDLE"; break; }

		case WM_MENURBUTTONUP: { MessageText = "WM_MENURBUTTONUP"; break; }
		case WM_MENUDRAG: { MessageText = "WM_MENUDRAG"; break; }
		case WM_MENUGETOBJECT: { MessageText = "WM_MENUGETOBJECT"; break; }
		case WM_UNINITMENUPOPUP: { MessageText = "WM_UNINITMENUPOPUP"; break; }
		case WM_MENUCOMMAND: { MessageText = "WM_MENUCOMMAND"; break; }

		case WM_CHANGEUISTATE: { MessageText = "WM_CHANGEUISTATE"; break; }
		case WM_UPDATEUISTATE: { MessageText = "WM_UPDATEUISTATE"; break; }
		case WM_QUERYUISTATE: { MessageText = "WM_QUERYUISTATE"; break; }

		case WM_CTLCOLORMSGBOX: { MessageText = "WM_CTLCOLORMSGBOX"; break; }
		case WM_CTLCOLOREDIT: { MessageText = "WM_CTLCOLOREDIT"; break; }
		case WM_CTLCOLORLISTBOX: { MessageText = "WM_CTLCOLORLISTBOX"; break; }
		case WM_CTLCOLORBTN: { MessageText = "WM_CTLCOLORBTN"; break; }
		case WM_CTLCOLORDLG: { MessageText = "WM_CTLCOLORDLG"; break; }
		case WM_CTLCOLORSCROLLBAR: { MessageText = "WM_CTLCOLORSCROLLBAR"; break; }
		case WM_CTLCOLORSTATIC: { MessageText = "WM_CTLCOLORSTATIC"; break; }

		case WM_MOUSEMOVE: { MessageText = "WM_MOUSEMOVE"; break; }
		case WM_LBUTTONDOWN: { MessageText = "WM_LBUTTONDOWN"; break; }
		case WM_LBUTTONUP: { MessageText = "WM_LBUTTONUP"; break; }
		case WM_LBUTTONDBLCLK: { MessageText = "WM_LBUTTONDBLCLK"; break; }
		case WM_RBUTTONDOWN: { MessageText = "WM_RBUTTONDOWN"; break; }
		case WM_RBUTTONUP: { MessageText = "WM_RBUTTONUP"; break; }
		case WM_RBUTTONDBLCLK: { MessageText = "WM_RBUTTONDBLCLK"; break; }
		case WM_MBUTTONDOWN: { MessageText = "WM_MBUTTONDOWN"; break; }
		case WM_MBUTTONUP: { MessageText = "WM_MBUTTONUP"; break; }
		case WM_MBUTTONDBLCLK: { MessageText = "WM_MBUTTONDBLCLK"; break; }
		case WM_MOUSEWHEEL: { MessageText = "WM_MOUSEWHEEL"; break; }
		case WM_XBUTTONDOWN: { MessageText = "WM_XBUTTONDOWN"; break; }
		case WM_XBUTTONUP: { MessageText = "WM_XBUTTONUP"; break; }
		case WM_XBUTTONDBLCLK: { MessageText = "WM_XBUTTONDBLCLK"; break; }

		case WM_PARENTNOTIFY: { MessageText = "WM_PARENTNOTIFY"; break; }
		case WM_ENTERMENULOOP: { MessageText = "WM_ENTERMENULOOP"; break; }
		case WM_EXITMENULOOP: { MessageText = "WM_EXITMENULOOP"; break; }
		case WM_NEXTMENU: { MessageText = "WM_NEXTMENU"; break; }
		case WM_SIZING: { MessageText = "WM_SIZING"; break; }
		case WM_CAPTURECHANGED: { MessageText = "WM_CAPTURECHANGED"; break; }
		case WM_MOVING: { MessageText = "WM_MOVING"; break; }

		case WM_POWERBROADCAST: { MessageText = "WM_POWERBROADCAST"; break; }

		case WM_DEVICECHANGE: { MessageText = "WM_DEVICECHANGE"; break; }

		case WM_MDICREATE: { MessageText = "WM_MDICREATE"; break; }
		case WM_MDIDESTROY: { MessageText = "WM_MDIDESTROY"; break; }
		case WM_MDIACTIVATE: { MessageText = "WM_MDIACTIVATE"; break; }
		case WM_MDIRESTORE: { MessageText = "WM_MDIRESTORE"; break; }
		case WM_MDINEXT: { MessageText = "WM_MDINEXT"; break; }
		case WM_MDIMAXIMIZE: { MessageText = "WM_MDIMAXIMIZE"; break; }
		case WM_MDITILE: { MessageText = "WM_MDITILE"; break; }
		case WM_MDICASCADE: { MessageText = "WM_MDICASCADE"; break; }
		case WM_MDIICONARRANGE: { MessageText = "WM_MDIICONARRANGE"; break; }
		case WM_MDIGETACTIVE: { MessageText = "WM_MDIGETACTIVE"; break; }

		case WM_MDISETMENU: { MessageText = "WM_MDISETMENU"; break; }
		case WM_ENTERSIZEMOVE: { MessageText = "WM_ENTERSIZEMOVE"; break; }
		case WM_EXITSIZEMOVE: { MessageText = "WM_EXITSIZEMOVE"; break; }
		case WM_DROPFILES: { MessageText = "WM_DROPFILES"; break; }
		case WM_MDIREFRESHMENU: { MessageText = "WM_MDIREFRESHMENU"; break; }

		case WM_IME_SETCONTEXT:
		{
			MessageText = "WM_IME_SETCONTEXT";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Window is active");
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Window is INactive");
			}

			break;
		}

		case WM_IME_NOTIFY:
		{
			MessageText = "WM_IME_NOTIFY";

			switch (wParam) {
				case IMN_CHANGECANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_CHANGECANDIDATE"); break; }
				case IMN_CLOSECANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_CLOSECANDIDATE"); break; }
				case IMN_CLOSESTATUSWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_CLOSESTATUSWINDOW"); break; }
				case IMN_GUIDELINE: { char_append(wParamBuffer, wParamBufferLength, "IMN_GUIDELINE"); break; }
				case IMN_OPENCANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_OPENCANDIDATE"); break; }
				case IMN_OPENSTATUSWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_OPENSTATUSWINDOW"); break; }
				case IMN_SETCANDIDATEPOS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCANDIDATEPOS"); break; }
				case IMN_SETCOMPOSITIONFONT: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCOMPOSITIONFONT"); break; }
				case IMN_SETCOMPOSITIONWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCOMPOSITIONWINDOW"); break; }
				case IMN_SETCONVERSIONMODE: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCONVERSIONMODE"); break; }
				case IMN_SETOPENSTATUS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETOPENSTATUS"); break; }
				case IMN_SETSENTENCEMODE: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETSENTENCEMODE"); break; }
				case IMN_SETSTATUSWINDOWPOS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETSTATUSWINDOWPOS"); break; }
			}

			break;
		}

		case WM_IME_CONTROL: { MessageText = "WM_IME_CONTROL"; break; }
		case WM_IME_COMPOSITIONFULL: { MessageText = "WM_IME_COMPOSITIONFULL"; break; }

		case WM_IME_SELECT:
		{
			MessageText = "WM_IME_SELECT";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Specified IME is selected");
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Specified IME is no longer selected");
			}

			char_append(lParamBuffer, lParamBufferLength, "Input locale identifier = ");
			char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);

			if ((lParam & 0xFFFF) == 0x0409) {
				char_append(lParamBuffer, lParamBufferLength, " (English US)");
			}
			else if ((lParam & 0xFFFF) == 0x0419) {
				char_append(lParamBuffer, lParamBufferLength, " (Russian RU)");
			}
			else if ((lParam & 0xFFFF) == 0x0422) {
				char_append(lParamBuffer, lParamBufferLength, " (Ukrainian UA)");
			}

			break;
		}

		case WM_IME_CHAR: { MessageText = "WM_IME_CHAR"; break; }

		case WM_IME_REQUEST:
		{
			MessageText = "WM_IME_REQUEST";

			switch (wParam) {
				case IMR_CANDIDATEWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMR_CANDIDATEWINDOW"); break; }
				case IMR_COMPOSITIONFONT: { char_append(wParamBuffer, wParamBufferLength, "IMR_COMPOSITIONFONT"); break; }
				case IMR_COMPOSITIONWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMR_COMPOSITIONWINDOW"); break; }
				case IMR_CONFIRMRECONVERTSTRING: { char_append(wParamBuffer, wParamBufferLength, "IMR_CONFIRMRECONVERTSTRING"); break; }
				case IMR_DOCUMENTFEED: { char_append(wParamBuffer, wParamBufferLength, "IMR_DOCUMENTFEED"); break; }
				case IMR_QUERYCHARPOSITION: { char_append(wParamBuffer, wParamBufferLength, "IMR_QUERYCHARPOSITION"); break; }
				case IMR_RECONVERTSTRING: { char_append(wParamBuffer, wParamBufferLength, "IMR_RECONVERTSTRING"); break; }
			}

			break;
		}

		case WM_IME_KEYDOWN: { MessageText = "WM_IME_KEYDOWN"; break; }
		case WM_IME_KEYUP: { MessageText = "WM_IME_KEYUP"; break; }

		case WM_MOUSEHOVER: { MessageText = "WM_MOUSEHOVER"; break; }
		case WM_MOUSELEAVE: { MessageText = "WM_MOUSELEAVE"; break; }
		case WM_NCMOUSEHOVER: { MessageText = "WM_NCMOUSEHOVER"; break; }
		case WM_NCMOUSELEAVE: { MessageText = "WM_NCMOUSELEAVE"; break; }
		case WM_WTSSESSION_CHANGE: { MessageText = "WM_WTSSESSION_CHANGE"; break; }

		case WM_TABLET_FIRST: { MessageText = "WM_TABLET_FIRST"; break; }
		case WM_TABLET_LAST: { MessageText = "WM_TABLET_LAST"; break; }

		case WM_CUT: { MessageText = "WM_CUT"; break; }
		case WM_COPY: { MessageText = "WM_COPY"; break; }
		case WM_PASTE: { MessageText = "WM_PASTE"; break; }
		case WM_CLEAR: { MessageText = "WM_CLEAR"; break; }
		case WM_UNDO: { MessageText = "WM_UNDO"; break; }
		case WM_RENDERFORMAT: { MessageText = "WM_RENDERFORMAT"; break; }
		case WM_RENDERALLFORMATS: { MessageText = "WM_RENDERALLFORMATS"; break; }
		case WM_DESTROYCLIPBOARD: { MessageText = "WM_DESTROYCLIPBOARD"; break; }
		case WM_DRAWCLIPBOARD: { MessageText = "WM_DRAWCLIPBOARD"; break; }
		case WM_PAINTCLIPBOARD: { MessageText = "WM_PAINTCLIPBOARD"; break; }
		case WM_VSCROLLCLIPBOARD: { MessageText = "WM_VSCROLLCLIPBOARD"; break; }
		case WM_SIZECLIPBOARD: { MessageText = "WM_SIZECLIPBOARD"; break; }
		case WM_ASKCBFORMATNAME: { MessageText = "WM_ASKCBFORMATNAME"; break; }
		case WM_CHANGECBCHAIN: { MessageText = "WM_CHANGECBCHAIN"; break; }
		case WM_HSCROLLCLIPBOARD: { MessageText = "WM_HSCROLLCLIPBOARD"; break; }
		case WM_QUERYNEWPALETTE: { MessageText = "WM_QUERYNEWPALETTE"; break; }
		case WM_PALETTEISCHANGING: { MessageText = "WM_PALETTEISCHANGING"; break; }
		case WM_PALETTECHANGED: { MessageText = "WM_PALETTECHANGED"; break; }
		case WM_HOTKEY: { MessageText = "WM_HOTKEY"; break; }

		case WM_PRINT: { MessageText = "WM_PRINT"; break; }
		case WM_PRINTCLIENT: { MessageText = "WM_PRINTCLIENT"; break; }

		case WM_APPCOMMAND: { MessageText = "WM_APPCOMMAND"; break; }

		case WM_THEMECHANGED: { MessageText = "WM_THEMECHANGED"; break; }

		case WM_CLIPBOARDUPDATE: { MessageText = "WM_CLIPBOARDUPDATE"; break; }

		case EM_GETSEL: { MessageText = "EM_GETSEL"; break; }
		case EM_SETSEL: { MessageText = "EM_SETSEL"; break; }
		case EM_GETRECT: { MessageText = "EM_GETRECT"; break; }
		case EM_SETRECT: { MessageText = "EM_SETRECT"; break; }
		case EM_SETRECTNP: { MessageText = "EM_SETRECTNP"; break; }
		case EM_SCROLL: { MessageText = "EM_SCROLL"; break; }
		case EM_LINESCROLL: { MessageText = "EM_LINESCROLL"; break; }
		case EM_SCROLLCARET: { MessageText = "EM_SCROLLCARET"; break; }
		case EM_GETMODIFY: { MessageText = "EM_GETMODIFY"; break; }
		case EM_SETMODIFY: { MessageText = "EM_SETMODIFY"; break; }
		case EM_GETLINECOUNT: { MessageText = "EM_GETLINECOUNT"; break; }
		case EM_LINEINDEX: { MessageText = "EM_LINEINDEX"; break; }
		case EM_SETHANDLE: { MessageText = "EM_SETHANDLE"; break; }
		case EM_GETHANDLE: { MessageText = "EM_GETHANDLE"; break; }
		case EM_GETTHUMB: { MessageText = "EM_GETTHUMB"; break; }
		case EM_LINELENGTH: { MessageText = "EM_LINELENGTH"; break; }
		case EM_REPLACESEL: { MessageText = "EM_REPLACESEL"; break; }
		case EM_GETLINE: { MessageText = "EM_GETLINE"; break; }
		case EM_CANUNDO: { MessageText = "EM_CANUNDO"; break; }
		case EM_UNDO: { MessageText = "EM_UNDO"; break; }
		case EM_FMTLINES: { MessageText = "EM_FMTLINES"; break; }
		case EM_LINEFROMCHAR: { MessageText = "EM_LINEFROMCHAR"; break; }
		case EM_SETTABSTOPS: { MessageText = "EM_SETTABSTOPS"; break; }
		case EM_SETPASSWORDCHAR: { MessageText = "EM_SETPASSWORDCHAR"; break; }
		case EM_EMPTYUNDOBUFFER: { MessageText = "EM_EMPTYUNDOBUFFER"; break; }
		case EM_GETFIRSTVISIBLELINE: { MessageText = "EM_GETFIRSTVISIBLELINE"; break; }
		case EM_SETREADONLY: { MessageText = "EM_SETREADONLY"; break; }
		case EM_SETWORDBREAKPROC: { MessageText = "EM_SETWORDBREAKPROC"; break; }
		case EM_GETWORDBREAKPROC: { MessageText = "EM_GETWORDBREAKPROC"; break; }
		case EM_GETPASSWORDCHAR: { MessageText = "EM_GETPASSWORDCHAR"; break; }
		case EM_SETMARGINS: { MessageText = "EM_SETMARGINS"; break; }
		case EM_GETMARGINS: { MessageText = "EM_GETMARGINS"; break; }
		case EM_SETLIMITTEXT: { MessageText = "EM_SETLIMITTEXT"; break; }
		case EM_GETLIMITTEXT: { MessageText = "EM_GETLIMITTEXT"; break; }
		case EM_POSFROMCHAR: { MessageText = "EM_POSFROMCHAR"; break; }
		case EM_CHARFROMPOS: { MessageText = "EM_CHARFROMPOS"; break; }
		case EM_SETIMESTATUS: { MessageText = "EM_SETIMESTATUS"; break; }
		case EM_GETIMESTATUS: { MessageText = "EM_GETIMESTATUS"; break; }
	}

	char_append(buffer, buffer_length, "; Message = ");

	if (MessageText) {
		char_append(buffer, buffer_length, MessageText);
	}
	else {
		char_append(buffer, buffer_length, Message0xBuffer);
	}

	char_append(buffer, buffer_length, "; wParam = ");

	if (strlen(wParamBuffer)) {
		char_append(buffer, buffer_length, wParamBuffer);
	}
	else {
		char_append(buffer, buffer_length, wParam0xBuffer);
	}

	char_append(buffer, buffer_length, "; lParam = ");

	if (strlen(lParamBuffer)) {
		char_append(buffer, buffer_length, lParamBuffer);
	}
	else {
		char_append(buffer, buffer_length, lParam0xBuffer);
	}

	error(buffer);
}
