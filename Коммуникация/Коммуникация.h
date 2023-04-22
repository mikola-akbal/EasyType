#pragma once




namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




/// Коммуникация между частями решения EasyType

#define Хук_Контроллер_64_Имя_Оконного_Класса (L"Window.Class.Hook.Controller.64.9C9A63F636E54685887172BEC782F064")

#define Хук_Контроллер_32_Имя_Оконного_Класса (L"Window.Class.Hook.Controller.32.CB2CD06E8EBB483BA105CDDF172B5A32")

#define EasyType_Имя_Оконного_Класса (L"Window.Class.EasyType.EAA37DFE85B344BC8E35834635235179")




#define WM_СООБЩЕНИЕ_ИЗ_ТРЕЯ (WM_APP + 12)




#define WM_Команда_Хук_Контроллеру_Установить_Хуки (WM_APP + 22)

#define WM_Команда_Хук_Контроллеру_Убрать_Хуки (WM_APP + 24)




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




#define LRESULT_Команды_Хук_Контроллера_Успех		(0x55738444)

#define LRESULT_Команды_Хук_Контроллера_Неудача		(0x7DD0F07B)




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
