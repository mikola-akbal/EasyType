/// Коммуникация между частями решения EasyType

#define Хук_Контроллер_64_Имя_Оконного_Класса (L"Hook.Controller.64.9C9A63F636E54685887172BEC782F064")

#define Хук_Контроллер_32_Имя_Оконного_Класса (L"Hook.Controller.32.CB2CD06E8EBB483BA105CDDF172B5A32")

#define EasyType_Имя_Оконного_Класса (L"EasyType.EAA37DFE85B344BC8E35834635235179")




#define WM_СООБЩЕНИЕ_ИЗ_ТРЕЯ (WM_APP + 12)




#define WM_УСТАНОВИТЬ_ХУКИ (WM_APP + 22)

#define WM_УБРАТЬ_ХУКИ (WM_APP + 24)




/*	LRESULT - это знаковое целое переменной длины
	На 64-битной платформе - это 64-битное целое
	На 32-битной платформе - это 32-битное целое

	----------------------------------------------

	typedef LONG_PTR LRESULT;

	#if defined(_WIN64)
		typedef __int64 LONG_PTR; 
	#else
		typedef long LONG_PTR;
	#endif

*/




#define LRESULT_УСПЕХ		((LRESULT)0x05738444)

#define LRESULT_НЕУДАЧА		((LRESULT)0x0DD0F07B)

#define LRESULT_НЕИЗВЕСТЕН	((LRESULT)0x0A7FD222)




/// <summary>
/// Посылается после активации раскладки вызовом ActivateKeyboardLayout().
/// Посылается после обработки сообщения WM_INPUTLANGCHANGE оконной процедурой.
/// 
/// wParam - Id потока, в котором произошли эти события.
/// 
/// WinDef.h:
/// 
/// typedef UINT_PTR WPARAM;
/// 
/// #if defined(_WIN64)
///     typedef unsigned __int64 UINT_PTR;
/// #else
///     typedef unsigned int UINT_PTR;
/// #endif
/// </summary>
#define WM_ИЗМЕНИЛАСЬ_РАСКЛАДКА_КЛАВИАТУРЫ (WM_APP + 28)
