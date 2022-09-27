#include "framework.h"

#include "Keyboard.h"

#include "..\..\M.low.level\common\generic.h"

KeyboardLayouts_ KeyboardLayouts = { null, null, null };

proc KeyboardInitialize() {
	KeyboardLayouts.EnglishUS   = LoadKeyboardLayoutW(L"00000409", 0);
	KeyboardLayouts.RussianRU   = LoadKeyboardLayoutW(L"00000419", 0);
	KeyboardLayouts.UkrainianUA = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */
}
