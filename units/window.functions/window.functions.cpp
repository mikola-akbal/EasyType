#include "..\..\common\framework.h"

#include "..\..\common\generic.h"
#include "..\errors\errors.h"
#include "..\strings\strings.h"
#include "window.functions.h"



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

const char *
get_window_message_mnemonic(uint32 Message) {
	switch (Message) {
		case WM_NULL: return "WM_NULL";
		case WM_CREATE: return "WM_CREATE";
		case WM_DESTROY: return "WM_DESTROY";
		case WM_MOVE: return "WM_MOVE";
		case WM_SIZE: return "WM_SIZE";
		case WM_ACTIVATE: return "WM_ACTIVATE";

		case WM_SETFOCUS: return "WM_SETFOCUS";
		case WM_KILLFOCUS: return "WM_KILLFOCUS";
		case WM_ENABLE: return "WM_ENABLE";
		case WM_SETREDRAW: return "WM_SETREDRAW";
		case WM_SETTEXT: return "WM_SETTEXT";
		case WM_GETTEXT: return "WM_GETTEXT";
		case WM_GETTEXTLENGTH: return "WM_GETTEXTLENGTH";
		case WM_PAINT: return "WM_PAINT";
		case WM_CLOSE: return "WM_CLOSE";

		case WM_QUERYENDSESSION: return "WM_QUERYENDSESSION";
		case WM_QUERYOPEN: return "WM_QUERYOPEN";
		case WM_ENDSESSION: return "WM_ENDSESSION";

		case WM_QUIT: return "WM_QUIT";
		case WM_ERASEBKGND: return "WM_ERASEBKGND";
		case WM_SYSCOLORCHANGE: return "WM_SYSCOLORCHANGE";
		case WM_SHOWWINDOW: return "WM_SHOWWINDOW";
		case WM_WININICHANGE: return "WM_WININICHANGE";

		case WM_DEVMODECHANGE: return "WM_DEVMODECHANGE";
		case WM_ACTIVATEAPP: return "WM_ACTIVATEAPP";
		case WM_FONTCHANGE: return "WM_FONTCHANGE";
		case WM_TIMECHANGE: return "WM_TIMECHANGE";
		case WM_CANCELMODE: return "WM_CANCELMODE";
		case WM_SETCURSOR: return "WM_SETCURSOR";
		case WM_MOUSEACTIVATE: return "WM_MOUSEACTIVATE";
		case WM_CHILDACTIVATE: return "WM_CHILDACTIVATE";
		case WM_QUEUESYNC: return "WM_QUEUESYNC";
		case WM_GETMINMAXINFO: return "WM_GETMINMAXINFO";
		
		case WM_PAINTICON: return "WM_PAINTICON";
		case WM_ICONERASEBKGND: return "WM_ICONERASEBKGND";
		case WM_NEXTDLGCTL: return "WM_NEXTDLGCTL";
		case WM_SPOOLERSTATUS: return "WM_SPOOLERSTATUS";
		case WM_DRAWITEM: return "WM_DRAWITEM";
		case WM_MEASUREITEM: return "WM_MEASUREITEM";
		case WM_DELETEITEM: return "WM_DELETEITEM";
		case WM_VKEYTOITEM: return "WM_VKEYTOITEM";
		case WM_CHARTOITEM: return "WM_CHARTOITEM";
		case WM_SETFONT: return "WM_SETFONT";
		case WM_GETFONT: return "WM_GETFONT";
		case WM_SETHOTKEY: return "WM_SETHOTKEY";
		case WM_GETHOTKEY: return "WM_GETHOTKEY";
		case WM_QUERYDRAGICON: return "WM_QUERYDRAGICON";
		case WM_COMPAREITEM: return "WM_COMPAREITEM";

		case WM_GETOBJECT: return "WM_GETOBJECT";

		case WM_COMPACTING: return "WM_COMPACTING";
		case WM_COMMNOTIFY: return "WM_COMMNOTIFY";
		case WM_WINDOWPOSCHANGING: return "WM_WINDOWPOSCHANGING";
		case WM_WINDOWPOSCHANGED: return "WM_WINDOWPOSCHANGED";
		
		case WM_POWER: return "WM_POWER";

		case WM_COPYDATA: return "WM_COPYDATA";
		case WM_CANCELJOURNAL: return "WM_CANCELJOURNAL";

		case WM_NOTIFY: return "WM_NOTIFY";
		case WM_INPUTLANGCHANGEREQUEST: return "WM_INPUTLANGCHANGEREQUEST";
		case WM_INPUTLANGCHANGE: return "WM_INPUTLANGCHANGE";
		case WM_TCARD: return "WM_TCARD";
		case WM_HELP: return "WM_HELP";
		case WM_USERCHANGED: return "WM_USERCHANGED";
		case WM_NOTIFYFORMAT: return "WM_NOTIFYFORMAT";

		case WM_CONTEXTMENU: return "WM_CONTEXTMENU";
		case WM_STYLECHANGING: return "WM_STYLECHANGING";
		case WM_STYLECHANGED: return "WM_STYLECHANGED";
		case WM_DISPLAYCHANGE: return "WM_DISPLAYCHANGE";
		case WM_GETICON: return "WM_GETICON";
		case WM_SETICON: return "WM_SETICON";

		case WM_NCCREATE: return "WM_NCCREATE";
		case WM_NCDESTROY: return "WM_NCDESTROY";
		case WM_NCCALCSIZE: return "WM_NCCALCSIZE";
		case WM_NCHITTEST: return "WM_NCHITTEST";
		case WM_NCPAINT: return "WM_NCPAINT";
		case WM_NCACTIVATE: return "WM_NCACTIVATE";
		case WM_GETDLGCODE: return "WM_GETDLGCODE";

		case WM_SYNCPAINT: return "WM_SYNCPAINT";

		case WM_NCMOUSEMOVE: return "WM_NCMOUSEMOVE";
		case WM_NCLBUTTONDOWN: return "WM_NCLBUTTONDOWN";
		case WM_NCLBUTTONUP: return "WM_NCLBUTTONUP";
		case WM_NCLBUTTONDBLCLK: return "WM_NCLBUTTONDBLCLK";
		case WM_NCRBUTTONDOWN: return "WM_NCRBUTTONDOWN";
		case WM_NCRBUTTONUP: return "WM_NCRBUTTONUP";
		case WM_NCRBUTTONDBLCLK: return "WM_NCRBUTTONDBLCLK";
		case WM_NCMBUTTONDOWN: return "WM_NCMBUTTONDOWN";
		case WM_NCMBUTTONUP: return "WM_NCMBUTTONUP";
		case WM_NCMBUTTONDBLCLK: return "WM_NCMBUTTONDBLCLK";

		case WM_NCXBUTTONDOWN: return "WM_NCXBUTTONDOWN";
		case WM_NCXBUTTONUP: return "WM_NCXBUTTONUP";
		case WM_NCXBUTTONDBLCLK: return "WM_NCXBUTTONDBLCLK";

		case WM_INPUT_DEVICE_CHANGE: return "WM_INPUT_DEVICE_CHANGE";
		
		case WM_INPUT: return "WM_INPUT";

		case WM_KEYDOWN: return "WM_KEYDOWN";
		case WM_KEYUP: return "WM_KEYUP";
		case WM_CHAR: return "WM_CHAR";
		case WM_DEADCHAR: return "WM_DEADCHAR";
		case WM_SYSKEYDOWN: return "WM_SYSKEYDOWN";
		case WM_SYSKEYUP: return "WM_SYSKEYUP";
		case WM_SYSCHAR: return "WM_SYSCHAR";
		case WM_SYSDEADCHAR: return "WM_SYSDEADCHAR";
		case WM_UNICHAR: return "WM_UNICHAR";
		case UNICODE_NOCHAR: return "UNICODE_NOCHAR";

		case WM_IME_STARTCOMPOSITION: return "WM_IME_STARTCOMPOSITION";
		case WM_IME_ENDCOMPOSITION: return "WM_IME_ENDCOMPOSITION";
		case WM_IME_COMPOSITION: return "WM_IME_COMPOSITION";

		case WM_INITDIALOG: return "WM_INITDIALOG";
		case WM_COMMAND: return "WM_COMMAND";
		case WM_SYSCOMMAND: return "WM_SYSCOMMAND";
		case WM_TIMER: return "WM_TIMER";
		case WM_HSCROLL: return "WM_HSCROLL";
		case WM_VSCROLL: return "WM_VSCROLL";
		case WM_INITMENU: return "WM_INITMENU";
		case WM_INITMENUPOPUP: return "WM_INITMENUPOPUP";

		case WM_MENUSELECT: return "WM_MENUSELECT";
		case WM_MENUCHAR: return "WM_MENUCHAR";
		case WM_ENTERIDLE: return "WM_ENTERIDLE";

		case WM_MENURBUTTONUP: return "WM_MENURBUTTONUP";
		case WM_MENUDRAG: return "WM_MENUDRAG";
		case WM_MENUGETOBJECT: return "WM_MENUGETOBJECT";
		case WM_UNINITMENUPOPUP: return "WM_UNINITMENUPOPUP";
		case WM_MENUCOMMAND: return "WM_MENUCOMMAND";

		case WM_CHANGEUISTATE: return "WM_CHANGEUISTATE";
		case WM_UPDATEUISTATE: return "WM_UPDATEUISTATE";
		case WM_QUERYUISTATE: return "WM_QUERYUISTATE";

		case WM_CTLCOLORMSGBOX: return "WM_CTLCOLORMSGBOX";
		case WM_CTLCOLOREDIT: return "WM_CTLCOLOREDIT";
		case WM_CTLCOLORLISTBOX: return "WM_CTLCOLORLISTBOX";
		case WM_CTLCOLORBTN: return "WM_CTLCOLORBTN";
		case WM_CTLCOLORDLG: return "WM_CTLCOLORDLG";
		case WM_CTLCOLORSCROLLBAR: return "WM_CTLCOLORSCROLLBAR";
		case WM_CTLCOLORSTATIC: return "WM_CTLCOLORSTATIC";

		case WM_MOUSEMOVE: return "WM_MOUSEMOVE";
		case WM_LBUTTONDOWN: return "WM_LBUTTONDOWN";
		case WM_LBUTTONUP: return "WM_LBUTTONUP";
		case WM_LBUTTONDBLCLK: return "WM_LBUTTONDBLCLK";
		case WM_RBUTTONDOWN: return "WM_RBUTTONDOWN";
		case WM_RBUTTONUP: return "WM_RBUTTONUP";
		case WM_RBUTTONDBLCLK: return "WM_RBUTTONDBLCLK";
		case WM_MBUTTONDOWN: return "WM_MBUTTONDOWN";
		case WM_MBUTTONUP: return "WM_MBUTTONUP";
		case WM_MBUTTONDBLCLK: return "WM_MBUTTONDBLCLK";
		case WM_MOUSEWHEEL: return "WM_MOUSEWHEEL";
		case WM_XBUTTONDOWN: return "WM_XBUTTONDOWN";
		case WM_XBUTTONUP: return "WM_XBUTTONUP";
		case WM_XBUTTONDBLCLK: return "WM_XBUTTONDBLCLK";

		case WM_PARENTNOTIFY: return "WM_PARENTNOTIFY";
		case WM_ENTERMENULOOP: return "WM_ENTERMENULOOP";
		case WM_EXITMENULOOP: return "WM_EXITMENULOOP";
		case WM_NEXTMENU: return "WM_NEXTMENU";
		case WM_SIZING: return "WM_SIZING";
		case WM_CAPTURECHANGED: return "WM_CAPTURECHANGED";
		case WM_MOVING: return "WM_MOVING";

		case WM_POWERBROADCAST: return "WM_POWERBROADCAST";

		case WM_DEVICECHANGE: return "WM_DEVICECHANGE";

		case WM_MDICREATE: return "WM_MDICREATE";
		case WM_MDIDESTROY: return "WM_MDIDESTROY";
		case WM_MDIACTIVATE: return "WM_MDIACTIVATE";
		case WM_MDIRESTORE: return "WM_MDIRESTORE";
		case WM_MDINEXT: return "WM_MDINEXT";
		case WM_MDIMAXIMIZE: return "WM_MDIMAXIMIZE";
		case WM_MDITILE: return "WM_MDITILE";
		case WM_MDICASCADE: return "WM_MDICASCADE";
		case WM_MDIICONARRANGE: return "WM_MDIICONARRANGE";
		case WM_MDIGETACTIVE: return "WM_MDIGETACTIVE";

		case WM_MDISETMENU: return "WM_MDISETMENU";
		case WM_ENTERSIZEMOVE: return "WM_ENTERSIZEMOVE";
		case WM_EXITSIZEMOVE: return "WM_EXITSIZEMOVE";
		case WM_DROPFILES: return "WM_DROPFILES";
		case WM_MDIREFRESHMENU: return "WM_MDIREFRESHMENU";

		case WM_IME_SETCONTEXT: return "WM_IME_SETCONTEXT";
		case WM_IME_NOTIFY: return "WM_IME_NOTIFY";
		case WM_IME_CONTROL: return "WM_IME_CONTROL";
		case WM_IME_COMPOSITIONFULL: return "WM_IME_COMPOSITIONFULL";
		case WM_IME_SELECT: return "WM_IME_SELECT";
		case WM_IME_CHAR: return "WM_IME_CHAR";
		case WM_IME_REQUEST: return "WM_IME_REQUEST";
		case WM_IME_KEYDOWN: return "WM_IME_KEYDOWN";
		case WM_IME_KEYUP: return "WM_IME_KEYUP";

		case WM_MOUSEHOVER: return "WM_MOUSEHOVER";
		case WM_MOUSELEAVE: return "WM_MOUSELEAVE";
		case WM_NCMOUSEHOVER: return "WM_NCMOUSEHOVER";
		case WM_NCMOUSELEAVE: return "WM_NCMOUSELEAVE";
		case WM_WTSSESSION_CHANGE: return "WM_WTSSESSION_CHANGE";

		case WM_TABLET_FIRST: return "WM_TABLET_FIRST";
		case WM_TABLET_LAST: return "WM_TABLET_LAST";

		case WM_CUT: return "WM_CUT";
		case WM_COPY: return "WM_COPY";
		case WM_PASTE: return "WM_PASTE";
		case WM_CLEAR: return "WM_CLEAR";
		case WM_UNDO: return "WM_UNDO";
		case WM_RENDERFORMAT: return "WM_RENDERFORMAT";
		case WM_RENDERALLFORMATS: return "WM_RENDERALLFORMATS";
		case WM_DESTROYCLIPBOARD: return "WM_DESTROYCLIPBOARD";
		case WM_DRAWCLIPBOARD: return "WM_DRAWCLIPBOARD";
		case WM_PAINTCLIPBOARD: return "WM_PAINTCLIPBOARD";
		case WM_VSCROLLCLIPBOARD: return "WM_VSCROLLCLIPBOARD";
		case WM_SIZECLIPBOARD: return "WM_SIZECLIPBOARD";
		case WM_ASKCBFORMATNAME: return "WM_ASKCBFORMATNAME";
		case WM_CHANGECBCHAIN: return "WM_CHANGECBCHAIN";
		case WM_HSCROLLCLIPBOARD: return "WM_HSCROLLCLIPBOARD";
		case WM_QUERYNEWPALETTE: return "WM_QUERYNEWPALETTE";
		case WM_PALETTEISCHANGING: return "WM_PALETTEISCHANGING";
		case WM_PALETTECHANGED: return "WM_PALETTECHANGED";
		case WM_HOTKEY: return "WM_HOTKEY";

		case WM_PRINT: return "WM_PRINT";
		case WM_PRINTCLIENT: return "WM_PRINTCLIENT";

		case WM_APPCOMMAND: return "WM_APPCOMMAND";

		case WM_THEMECHANGED: return "WM_THEMECHANGED";

		case WM_CLIPBOARDUPDATE: return "WM_CLIPBOARDUPDATE";
	}

	return "Мнемоника отсуцтвует";
}
