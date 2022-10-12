#include "framework.h"

#include "Keyboard.h"

#include "units\generic.h"

Keyboard_Layouts_ Keyboard_Layouts = { null, null, null };

proc Keyboard_Initialize() {
	Keyboard_Layouts.English_US   = LoadKeyboardLayoutW(L"00000409", 0);
	Keyboard_Layouts.Russian_RU   = LoadKeyboardLayoutW(L"00000419", 0);
	Keyboard_Layouts.Ukrainian_UA = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */
}
