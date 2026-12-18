namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"
#include "Память.h"
#include "Строка.h"
#include "Процесс.h"




namespace
Процесс
{
	proc
	Создать
	(
		readonly uni_16_le * readonly Путь,
		readonly uni_16_le * readonly Аргументы
	)
	{
		if (Путь == null)
		{
			Процесс::Исключение Исключение;

			Исключение.Сообщение = L"Путь == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		readonly
		uint
		Длина_Буфера_В_Символах =
		2048;

		uni_16_le
		Буфер[Длина_Буфера_В_Символах];




		Буфер[0] = 0;




		Строка::Uni_16_Le::Добавить_В_Конец
		(
			Буфер,						// uni_16_le * readonly Назначение
			Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
			L"\""						// readonly uni_16_le * readonly Добавить_В_Конец
		);

		Строка::Uni_16_Le::Добавить_В_Конец
		(
			Буфер,						// uni_16_le * readonly Назначение
			Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
			Путь						// readonly uni_16_le * readonly Добавить_В_Конец
		);

		Строка::Uni_16_Le::Добавить_В_Конец
		(
			Буфер,						// uni_16_le * readonly Назначение
			Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
			L"\""						// readonly uni_16_le * readonly Добавить_В_Конец
		);




		if (Аргументы != null)
		{
			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				L" "						// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				Аргументы					// readonly uni_16_le * readonly Добавить_В_Конец
			);
		}




		Фреймворк::STARTUPINFOW
		Startup_Info_W;

		Память::Обнулить(&Startup_Info_W, length(Фреймворк::STARTUPINFOW));

		Startup_Info_W.cb =
		length(Фреймворк::STARTUPINFOW);

		Фреймворк::PROCESS_INFORMATION
		Process_Information;




		readonly
		Фреймворк::BOOL
		Результат =
		CreateProcessW
		(
			Путь,						// [in, optional]      LPCWSTR               lpApplicationName
			Буфер,						// [in, out, optional] LPWSTR                lpCommandLine
			NULL,						// [in, optional]      LPSECURITY_ATTRIBUTES lpProcessAttributes
			NULL,						// [in, optional]      LPSECURITY_ATTRIBUTES lpThreadAttributes
			FALSE,						// [in]                BOOL                  bInheritHandles
			NORMAL_PRIORITY_CLASS,		// [in]                DWORD                 dwCreationFlags
			NULL,						// [in, optional]      LPVOID                lpEnvironment
			NULL,						// [in, optional]      LPCWSTR               lpCurrentDirectory
			&Startup_Info_W,			// [in]                LPSTARTUPINFOW        lpStartupInfo
			&Process_Information		// [out]               LPPROCESS_INFORMATION lpProcessInformation
		);




		if (!Результат)
		{
			Процесс::Исключение Исключение;

			Исключение.Сообщение = L"Ошибка в CreateProcessW()";

			Исключение.GetLastError = Фреймворк::GetLastError();

			Исключение.Параметры_Uni_16_Le[0] = Путь;

			Исключение.Параметры_Uni_16_Le[1] = Аргументы;

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}
	}




	uint32
	Id_Текущего()
	{
		return
		Фреймворк::GetCurrentProcessId();
	}
}
