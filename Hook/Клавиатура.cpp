#include "framework.h"

#include "Клавиатура.h"

#include "units\generic.h"




Раскладки_Клавиатур_ Раскладки_Клавиатур = { null, null, null };




proc
Клавиатура_Инициализировать()
{
	Раскладки_Клавиатур.English_US   = LoadKeyboardLayoutW(L"00000409", 0);
	Раскладки_Клавиатур.Russian_RU   = LoadKeyboardLayoutW(L"00000419", 0);
	Раскладки_Клавиатур.Ukrainian_UA = LoadKeyboardLayoutW(L"00020422", 0); /* Украинская расширенная */
}
