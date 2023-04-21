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
#include "Клавиша.h"




namespace Клавиша
{
	readonly
	uni_16_le *
	Мнемоника(readonly uint8 Клавиша)
	{
		branch(Клавиша)
		{
			equal VK_LBUTTON : return L"VK_LBUTTON";		// 0x01	Left mouse button

			equal VK_RBUTTON : return L"VK_RBUTTON";		// 0x02	Right mouse button

			equal VK_CANCEL : return L"VK_CANCEL";			// 0x03	Control-break processing

			equal VK_MBUTTON : return L"VK_MBUTTON";		// 0x04	Middle mouse button (three-button mouse)

			equal VK_XBUTTON1 : return L"VK_XBUTTON1";		// 0x05	X1 mouse button

			equal VK_XBUTTON2 : return L"VK_XBUTTON2";		// 0x06	X2 mouse button




			equal 0x07 : return L"0x07 - Undefined";	// 0x07 Undefined




			equal VK_BACK : return L"VK_BACK";			// 0x08	BACKSPACE key

			equal VK_TAB : return L"VK_TAB";			// 0x09	TAB key




			equal 0x0A : return L"0x0A - Reserved";			// 0x0A-0B Reserved

			equal 0x0B : return L"0x0B - Reserved";			// 0x0A-0B Reserved




			equal VK_CLEAR : return L"VK_CLEAR";		// 0x0C	CLEAR key

			equal VK_RETURN : return L"VK_RETURN";		// 0x0D	ENTER key




			equal 0x0E : return L"0x0E - Undefined";			// 0x0E-0F	Undefined

			equal 0x0F : return L"0x0F - Undefined";			// 0x0E-0F	Undefined




			equal VK_SHIFT : return L"VK_SHIFT";			// 0x10	SHIFT key

			equal VK_CONTROL : return L"VK_CONTROL";		// 0x11	CTRL key

			equal VK_MENU : return L"VK_MENU";				// 0x12	ALT key

			equal VK_PAUSE : return L"VK_PAUSE";			// 0x13	PAUSE key

			equal VK_CAPITAL : return L"VK_CAPITAL";		// 0x14	CAPS LOCK key




			equal VK_KANA : return L"VK_KANA | VK_HANGUL";		// 0x15	IME Kana mode

			equal VK_IME_ON : return L"VK_IME_ON";				// 0x16	IME On

			equal VK_JUNJA : return L"VK_JUNJA";				// 0x17	IME Junja mode

			equal VK_FINAL : return L"VK_FINAL";				// 0x18 IME final mode

			equal VK_HANJA : return L"VK_HANJA | VK_KANJI";		// 0x19 IME Hanja mode

			equal VK_IME_OFF : return L"VK_IME_OFF";			// 0x1A IME Off

			equal VK_ESCAPE : return L"VK_ESCAPE";				// 0x1B ESC key

			equal VK_CONVERT : return L"VK_CONVERT";			// 0x1C IME convert

			equal VK_NONCONVERT : return L"VK_NONCONVERT";		// 0x1D IME nonconvert

			equal VK_ACCEPT : return L"VK_ACCEPT";				// 0x1E IME accept

			equal VK_MODECHANGE : return L"VK_MODECHANGE";		// 0x1F IME mode change request




			equal VK_SPACE : return L"VK_SPACE";		// 0x20 SPACEBAR




			equal VK_PRIOR : return L"VK_PRIOR";		// 0x21 PAGE UP key

			equal VK_NEXT : return L"VK_NEXT";			// 0x22 PAGE DOWN key



			equal VK_END : return L"VK_END";		// 0x23 END key

			equal VK_HOME : return L"VK_HOME";		// 0x24 HOME key




			equal VK_LEFT : return L"VK_LEFT";			// 0x25 LEFT ARROW key

			equal VK_UP : return L"VK_UP";				// 0x26 UP ARROW key

			equal VK_RIGHT : return L"VK_RIGHT";		// 0x27 RIGHT ARROW key

			equal VK_DOWN : return L"VK_DOWN";			// 0x28 DOWN ARROW key




			equal VK_SELECT : return L"VK_SELECT";			// 0x29 SELECT key

			equal VK_PRINT : return L"VK_PRINT";			// 0x2A PRINT key

			equal VK_EXECUTE : return L"VK_EXECUTE";		// 0x2B EXECUTE key

			equal VK_SNAPSHOT : return L"VK_SNAPSHOT";		// 0x2C PRINT SCREEN key

			equal VK_INSERT : return L"VK_INSERT";			// 0x2D INS key

			equal VK_DELETE : return L"VK_DELETE";			// 0x2E DEL key

			equal VK_HELP : return L"VK_HELP";				// 0x2F HELP key




			equal VK_0 : return L"VK_0";		// 0x30 0 key

			equal VK_1 : return L"VK_1";		// 0x31 1 key

			equal VK_2 : return L"VK_2";		// 0x32 2 key

			equal VK_3 : return L"VK_3";		// 0x33 3 key

			equal VK_4 : return L"VK_4";		// 0x34 4 key

			equal VK_5 : return L"VK_5";		// 0x35 5 key

			equal VK_6 : return L"VK_6";		// 0x36 6 key

			equal VK_7 : return L"VK_7";		// 0x37 7 key

			equal VK_8 : return L"VK_8";		// 0x38 8 key

			equal VK_9 : return L"VK_9";		// 0x39 9 key




			equal 0x3A : return L"0x3A - Undefined";		// 0x3A-40 Undefined

			equal 0x3B : return L"0x3B - Undefined";		// 0x3A-40 Undefined

			equal 0x3C : return L"0x3C - Undefined";		// 0x3A-40 Undefined

			equal 0x3D : return L"0x3D - Undefined";		// 0x3A-40 Undefined

			equal 0x3E : return L"0x3E - Undefined";		// 0x3A-40 Undefined

			equal 0x3F : return L"0x3F - Undefined";		// 0x3A-40 Undefined

			equal 0x40 : return L"0x40 - Undefined";		// 0x3A-40 Undefined




			equal VK_A : return L"VK_A";		// 0x41 A key

			equal VK_B : return L"VK_B";		// 0x42 B key

			equal VK_C : return L"VK_C";		// 0x43 C key

			equal VK_D : return L"VK_D";		// 0x44 D key

			equal VK_E : return L"VK_E";		// 0x45 E key

			equal VK_F : return L"VK_F";		// 0x46 F key

			equal VK_G : return L"VK_G";		// 0x47 G key

			equal VK_H : return L"VK_H";		// 0x48	H key

			equal VK_I : return L"VK_I";		// 0x49	I key

			equal VK_J : return L"VK_J";		// 0x4A	J key

			equal VK_K : return L"VK_K";		// 0x4B	K key

			equal VK_L : return L"VK_L";		// 0x4C	L key

			equal VK_M : return L"VK_M";		// 0x4D	M key

			equal VK_N : return L"VK_N";		// 0x4E	N key

			equal VK_O : return L"VK_O";		// 0x4F	O key

			equal VK_P : return L"VK_P";		// 0x50	P key

			equal VK_Q : return L"VK_Q";		// 0x51	Q key

			equal VK_R : return L"VK_R";		// 0x52	R key

			equal VK_S : return L"VK_S";		// 0x53	S key

			equal VK_T : return L"VK_T";		// 0x54	T key

			equal VK_U : return L"VK_U";		// 0x55	U key

			equal VK_V : return L"VK_V";		// 0x56	V key

			equal VK_W : return L"VK_W";		// 0x57	W key

			equal VK_X : return L"VK_X";		// 0x58	X key

			equal VK_Y : return L"VK_Y";		// 0x59	Y key

			equal VK_Z : return L"VK_Z";		// 0x5A	Z key




			equal VK_LWIN : return L"VK_LWIN";		// 0x5B Left Windows key(Natural keyboard)

			equal VK_RWIN : return L"VK_RWIN";		// 0x5C Right Windows key(Natural keyboard)

			equal VK_APPS : return L"VK_APPS";		// 0x5D Applications key(Natural keyboard)




			equal 0x5E : return L"0x5E - Reserved";		// 0x5E Reserved




			equal VK_SLEEP : return L"VK_SLEEP";		// 0x5F	Computer Sleep key




			equal VK_NUMPAD0 : return L"VK_NUMPAD0";		// 0x60	Numeric keypad 0 key

			equal VK_NUMPAD1 : return L"VK_NUMPAD1";		// 0x61	Numeric keypad 1 key

			equal VK_NUMPAD2 : return L"VK_NUMPAD2";		// 0x62	Numeric keypad 2 key

			equal VK_NUMPAD3 : return L"VK_NUMPAD3";		// 0x63	Numeric keypad 3 key

			equal VK_NUMPAD4 : return L"VK_NUMPAD4";		// 0x64	Numeric keypad 4 key

			equal VK_NUMPAD5 : return L"VK_NUMPAD5";		// 0x65	Numeric keypad 5 key

			equal VK_NUMPAD6 : return L"VK_NUMPAD6";		// 0x66	Numeric keypad 6 key

			equal VK_NUMPAD7 : return L"VK_NUMPAD7";		// 0x67	Numeric keypad 7 key

			equal VK_NUMPAD8 : return L"VK_NUMPAD8";		// 0x68	Numeric keypad 8 key

			equal VK_NUMPAD9 : return L"VK_NUMPAD9";		// 0x69	Numeric keypad 9 key




			equal VK_MULTIPLY : return L"VK_MULTIPLY";			// 0x6A	Multiply key

			equal VK_ADD : return L"VK_ADD";					// 0x6B	Add key

			equal VK_SEPARATOR : return L"VK_SEPARATOR";		// 0x6C	Separator key

			equal VK_SUBTRACT : return L"VK_SUBTRACT";			// 0x6D	Subtract key

			equal VK_DECIMAL : return L"VK_DECIMAL";			// 0x6E	Decimal key

			equal VK_DIVIDE : return L"VK_DIVIDE";				// 0x6F	Divide key




			equal VK_F1 : return L"VK_F1";			// 0x70	F1 key

			equal VK_F2 : return L"VK_F2";			// 0x71	F2 key

			equal VK_F3 : return L"VK_F3";			// 0x72	F3 key

			equal VK_F4 : return L"VK_F4";			// 0x73	F4 key

			equal VK_F5 : return L"VK_F5";			// 0x74	F5 key

			equal VK_F6 : return L"VK_F6";			// 0x75	F6 key

			equal VK_F7 : return L"VK_F7";			// 0x76	F7 key

			equal VK_F8 : return L"VK_F8";			// 0x77	F8 key

			equal VK_F9 : return L"VK_F9";			// 0x78	F9 key

			equal VK_F10 : return L"VK_F10";		// 0x79	F10 key

			equal VK_F11 : return L"VK_F11";		// 0x7A	F11 key

			equal VK_F12 : return L"VK_F12";		// 0x7B	F12 key

			equal VK_F13 : return L"VK_F13";		// 0x7C	F13 key

			equal VK_F14 : return L"VK_F14";		// 0x7D	F14 key

			equal VK_F15 : return L"VK_F15";		// 0x7E	F15 key

			equal VK_F16 : return L"VK_F16";		// 0x7F	F16 key

			equal VK_F17 : return L"VK_F17";		// 0x80	F17 key

			equal VK_F18 : return L"VK_F18";		// 0x81	F18 key

			equal VK_F19 : return L"VK_F19";		// 0x82	F19 key

			equal VK_F20 : return L"VK_F20";		// 0x83	F20 key

			equal VK_F21 : return L"VK_F21";		// 0x84	F21 key

			equal VK_F22 : return L"VK_F22";		// 0x85	F22 key

			equal VK_F23 : return L"VK_F23";		// 0x86	F23 key

			equal VK_F24 : return L"VK_F24";		// 0x87	F24 key




			equal 0x88 : return L"0x88 - Unassigned";		// 0x88-8F Unassigned

			equal 0x89 : return L"0x89 - Unassigned";		// 0x88-8F Unassigned

			equal 0x8A : return L"0x8A - Unassigned";		// 0x88-8F Unassigned

			equal 0x8B : return L"0x8B - Unassigned";		// 0x88-8F Unassigned

			equal 0x8C : return L"0x8C - Unassigned";		// 0x88-8F Unassigned

			equal 0x8E : return L"0x8E - Unassigned";		// 0x88-8F Unassigned

			equal 0x8D : return L"0x8D - Unassigned";		// 0x88-8F Unassigned

			equal 0x8F : return L"0x8F - Unassigned";		// 0x88-8F Unassigned




			equal VK_NUMLOCK : return L"VK_NUMLOCK";		// 0x90	NUM LOCK key

			equal VK_SCROLL : return L"VK_SCROLL";			// 0x91	SCROLL LOCK key




			equal 0x92 : return L"0x92 - OEM specific";		// 0x92-96 OEM specific

			equal 0x93 : return L"0x93 - OEM specific";		// 0x92-96 OEM specific

			equal 0x94 : return L"0x94 - OEM specific";		// 0x92-96 OEM specific

			equal 0x95 : return L"0x95 - OEM specific";		// 0x92-96 OEM specific

			equal 0x96 : return L"0x96 - OEM specific";		// 0x92-96 OEM specific




			equal 0x97 : return L"0x97 - Unassigned";		// 0x97-9F Unassigned

			equal 0x98 : return L"0x98 - Unassigned";		// 0x97-9F Unassigned

			equal 0x99 : return L"0x99 - Unassigned";		// 0x97-9F Unassigned

			equal 0x9A : return L"0x9A - Unassigned";		// 0x97-9F Unassigned

			equal 0x9B : return L"0x9B - Unassigned";		// 0x97-9F Unassigned

			equal 0x9C : return L"0x9C - Unassigned";		// 0x97-9F Unassigned

			equal 0x9D : return L"0x9D - Unassigned";		// 0x97-9F Unassigned

			equal 0x9E : return L"0x9E - Unassigned";		// 0x97-9F Unassigned

			equal 0x9F : return L"0x9F - Unassigned";		// 0x97-9F Unassigned




			equal VK_LSHIFT : return L"VK_LSHIFT";		// 0xA0	Left SHIFT key

			equal VK_RSHIFT : return L"VK_RSHIFT";		// 0xA1	Right SHIFT key




			equal VK_LCONTROL : return L"VK_LCONTROL";		// 0xA2	Left CONTROL key

			equal VK_RCONTROL : return L"VK_RCONTROL";		// 0xA3	Right CONTROL key




			equal VK_LMENU : return L"VK_LMENU";		// 0xA4	Left ALT key

			equal VK_RMENU : return L"VK_RMENU";		// 0xA5	Right ALT key




			equal VK_BROWSER_BACK : return L"VK_BROWSER_BACK";					// 0xA6	Browser Back key

			equal VK_BROWSER_FORWARD : return L"VK_BROWSER_FORWARD";			// 0xA7	Browser Forward key

			equal VK_BROWSER_REFRESH : return L"VK_BROWSER_REFRESH";			// 0xA8	Browser Refresh key

			equal VK_BROWSER_STOP : return L"VK_BROWSER_STOP";					// 0xA9	Browser Stop key

			equal VK_BROWSER_SEARCH : return L"VK_BROWSER_SEARCH";				// 0xAA	Browser Search key

			equal VK_BROWSER_FAVORITES : return L"VK_BROWSER_FAVORITES";		// 0xAB	Browser Favorites key

			equal VK_BROWSER_HOME : return L"VK_BROWSER_HOME";					// 0xAC	Browser Start and Home key




			equal VK_VOLUME_MUTE : return L"VK_VOLUME_MUTE";		// 0xAD	Volume Mute key

			equal VK_VOLUME_DOWN : return L"VK_VOLUME_DOWN";		// 0xAE	Volume Down key

			equal VK_VOLUME_UP : return L"VK_VOLUME_UP";			// 0xAF	Volume Up key




			equal VK_MEDIA_NEXT_TRACK : return L"VK_MEDIA_NEXT_TRACK";		// 0xB0	Next Track key

			equal VK_MEDIA_PREV_TRACK : return L"VK_MEDIA_PREV_TRACK";		// 0xB1	Previous Track key

			equal VK_MEDIA_STOP : return L"VK_MEDIA_STOP";					// 0xB2	Stop Media key

			equal VK_MEDIA_PLAY_PAUSE : return L"VK_MEDIA_PLAY_PAUSE";		// 0xB3	Play / Pause Media key




			equal VK_LAUNCH_MAIL : return L"VK_LAUNCH_MAIL";						// 0xB4	Start Mail key

			equal VK_LAUNCH_MEDIA_SELECT : return L"VK_LAUNCH_MEDIA_SELECT";		// 0xB5	Select Media key

			equal VK_LAUNCH_APP1 : return L"VK_LAUNCH_APP1";						// 0xB6	Start Application 1 key

			equal VK_LAUNCH_APP2 : return L"VK_LAUNCH_APP2";						// 0xB7	Start Application 2 key




			equal 0xB8 : return L"0xB8 - Reserved";		// 0xB8 - B9 Reserved

			equal 0xB9 : return L"0xB9 - Reserved";		// 0xB8 - B9 Reserved




			equal VK_OEM_1 : return L"VK_OEM_1";				// 0xBA	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the ';:' key

			equal VK_OEM_PLUS : return L"VK_OEM_PLUS";			// 0xBB	For any country / region, the '+' key

			equal VK_OEM_COMMA : return L"VK_OEM_COMMA";		// 0xBC	For any country / region, the ',' key

			equal VK_OEM_MINUS : return L"VK_OEM_MINUS";		// 0xBD	For any country / region, the '-' key

			equal VK_OEM_PERIOD : return L"VK_OEM_PERIOD";		// 0xBE	For any country / region, the '.' key

			equal VK_OEM_2 : return L"VK_OEM_2";				// 0xBF	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the '/?' key

			equal VK_OEM_3 : return L"VK_OEM_3";				// 0xC0	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the '`~' key




			equal 0xC1 : return L"0xC1 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC2 : return L"0xC2 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC3 : return L"0xC3 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC4 : return L"0xC4 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC5 : return L"0xC5 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC6 : return L"0xC6 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC7 : return L"0xC7 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC8 : return L"0xC8 - Reserved";		// 0xC1-D7 Reserved

			equal 0xC9 : return L"0xC9 - Reserved";		// 0xC1-D7 Reserved

			equal 0xCA : return L"0xCA - Reserved";		// 0xC1-D7 Reserved

			equal 0xCB : return L"0xCB - Reserved";		// 0xC1-D7 Reserved

			equal 0xCC : return L"0xCC - Reserved";		// 0xC1-D7 Reserved

			equal 0xCD : return L"0xCD - Reserved";		// 0xC1-D7 Reserved

			equal 0xCE : return L"0xCE - Reserved";		// 0xC1-D7 Reserved

			equal 0xCF : return L"0xCF - Reserved";		// 0xC1-D7 Reserved

			equal 0xD0 : return L"0xD0 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD1 : return L"0xD1 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD2 : return L"0xD2 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD3 : return L"0xD3 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD4 : return L"0xD4 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD5 : return L"0xD5 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD6 : return L"0xD6 - Reserved";		// 0xC1-D7 Reserved

			equal 0xD7 : return L"0xD7 - Reserved";		// 0xC1-D7 Reserved




			equal 0xD8 : return L"0xD8 - Unassigned";		// 0xD8-DA Unassigned

			equal 0xD9 : return L"0xD9 - Unassigned";		// 0xD8-DA Unassigned

			equal 0xDA : return L"0xDA - Unassigned";		// 0xD8-DA Unassigned




			equal VK_OEM_4 : return L"VK_OEM_4";		// 0xDB	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the '[{' key

			equal VK_OEM_5 : return L"VK_OEM_5";		// 0xDC	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the '\|' key

			equal VK_OEM_6 : return L"VK_OEM_6";		// 0xDD	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the ']}' key

			equal VK_OEM_7 : return L"VK_OEM_7";		// 0xDE	Used for miscellaneous characters; it can vary by keyboard.For the US standard keyboard, the 'single-quote/double-quote' key

			equal VK_OEM_8 : return L"VK_OEM_8";		// 0xDF	Used for miscellaneous characters; it can vary by keyboard.




			equal 0xE0 : return L"0xE0 - Reserved";		// 0xE0 Reserved




			equal 0xE1 : return L"0xE1 - OEM specific";		// 0xE1 OEM specific




			equal VK_OEM_102 : return L"VK_OEM_102";		// 0xE2	The <> keys on the US standard keyboard, or the \\ | key on the non - US 102 - key keyboard




			equal 0xE3 : return L"0xE3 - OEM specific";		// 0xE3-E4 OEM specific

			equal 0xE4 : return L"0xE4 - OEM specific";		// 0xE3-E4 OEM specific




			equal VK_PROCESSKEY : return L"VK_PROCESSKEY";		// 0xE5	IME PROCESS key




			equal 0xE6 : return L"0xE6 - OEM specific";		// 0xE6 OEM specific




			equal VK_PACKET : return L"VK_PACKET";			// 0xE7	Used to pass Unicode characters as if they were keystrokes.The VK_PACKET key is the low word of a 32 - bit Virtual Key value used for non - keyboard input methods.For more information, see Remark in KEYBDINPUT, SendInput, WM_KEYDOWN, and WM_KEYUP




			equal 0xE8 : return L"0xE8 - Unassigned";		// 0xE8	Unassigned




			equal 0xE9 : return L"0xE9 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xEA : return L"0xEA - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xEB : return L"0xEB - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xEC : return L"0xEC - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xED : return L"0xED - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xEE : return L"0xEE - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xEF : return L"0xEF - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF0 : return L"0xF0 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF1 : return L"0xF1 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF2 : return L"0xF2 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF3 : return L"0xF3 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF4 : return L"0xF4 - OEM specific";		// 0xE9-F5 OEM specific

			equal 0xF5 : return L"0xF5 - OEM specific";		// 0xE9-F5 OEM specific




			equal VK_ATTN : return L"VK_ATTN";					// 0xF6	Attn key

			equal VK_CRSEL : return L"VK_CRSEL";				// 0xF7	CrSel key

			equal VK_EXSEL : return L"VK_EXSEL";				// 0xF8	ExSel key

			equal VK_EREOF : return L"VK_EREOF";				// 0xF9	Erase EOF key

			equal VK_PLAY : return L"VK_PLAY";					// 0xFA	Play key

			equal VK_ZOOM : return L"VK_ZOOM";					// 0xFB	Zoom key

			equal VK_NONAME : return L"VK_NONAME";				// 0xFC	Reserved

			equal VK_PA1 : return L"VK_PA1";					// 0xFD	PA1 key

			equal VK_OEM_CLEAR : return L"VK_OEM_CLEAR";		// 0xFE	Clear key




			other: return null;
		}
	}
}
