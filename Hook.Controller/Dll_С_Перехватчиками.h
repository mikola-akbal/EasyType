#pragma once

#include "units\generic.h"




/// <summary>
/// Dll с перехватчиками
/// </summary>
namespace Dll_С_Перехватчиками
{
	/// <summary>
	/// Загружает Dll с перехватчиками
	/// </summary>
	bool Загрузить();




	/// <summary>
	/// Освобождает Dll с перехватчиками
	/// </summary>
	proc Освободить();




	/// <summary>
	/// Описатель Dll с перехватчиками
	/// </summary>
	extern HMODULE Описатель;




	/// <summary>
	/// Указатель на Keyboard_Procedure()
	/// </summary>
	extern HOOKPROC Keyboard_Procedure;




	/// <summary>
	/// Указатель на Window_Procedure_Return()
	/// </summary>
	extern HOOKPROC Window_Procedure_Return;
}
