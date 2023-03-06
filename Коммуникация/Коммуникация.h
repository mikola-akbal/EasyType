/// Коммуникация между частями решения EasyType

#define Хук_Контроллер_64_Имя_Оконного_Класса (L"Window.Class.9C9A63F636E54685887172BEC782F064")

#define Хук_Контроллер_32_Имя_Оконного_Класса (L"Window.Class.CB2CD06E8EBB483BA105CDDF172B5A32")

#define EasyType_Имя_Оконного_Класса (L"Window.Class.EAA37DFE85B344BC8E35834635235179")




#define WM_СООБЩЕНИЕ_ИЗ_ТРЕЯ (WM_APP + 12)




/// <summary>
/// Посылается при получении сообщения WM_INPUTLANGCHANGE
/// </summary>
#define WM_ИЗМЕНИЛСЯ_ЯЗЫК_ВВОДА (WM_APP + 27)




/// <summary>
/// Посылается при активации раскладки вызовом ActivateKeyboardLayout()
/// </summary>
#define WM_АКТИВИРОВАНА_РАСКЛАДКА_КЛАВИАТУРЫ (WM_APP + 40)
