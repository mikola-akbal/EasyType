#pragma once

#include "units\generic.h"




/// <summary>
/// Dll с хуками
/// </summary>
namespace Dll_С_Хуками
{
	/// <summary>
	/// Загружает Dll с хуками
	/// </summary>
	bool Загрузить();




	/// <summary>
	/// Освобождает Dll с хуками
	/// </summary>
	proc Освободить();




	/// <summary>
	/// Описатель Dll с хуками
	/// </summary>
	extern HMODULE Описатель;




	/// <summary>
	/// Указатель на GetMessage_Procedure()
	/// </summary>
	extern HOOKPROC GetMessage_Procedure;




	/// <summary>
	/// Указатель на Window_Procedure_Return()
	/// </summary>
	extern HOOKPROC Window_Procedure_Return;
}
