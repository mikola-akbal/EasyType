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
#include "Строка.h"
#include "Процесс.h"




namespace Процесс
{
	proc
	Создать(readonly uni_16_le * readonly Путь, readonly uni_16_le * readonly Аргументы)
	{
		if (Путь == null)
		{
			Исключение_Процесса Исключение_Процесса;

			Исключение_Процесса.Сообщение = L"Путь == null";

			Исключение_Процесса.Файл = __FILEW__;

			Исключение_Процесса.Номер_Строки = __LINE__;

			throw Исключение_Процесса;
		}




		readonly uint Длина_Буфера_В_Символах = 2048;

		uni_16_le Буфер[Длина_Буфера_В_Символах];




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




		Фреймворк::STARTUPINFOW Startup_Info_W;

		Память::Обнулить(&Startup_Info_W, length(Фреймворк::STARTUPINFOW));

		Startup_Info_W.cb = length(Фреймворк::STARTUPINFOW);

		Фреймворк::PROCESS_INFORMATION Process_Information;




		Фреймворк::BOOL Результат = CreateProcessW
		(
			Путь,						// [in, optional]      LPCWSTR               lpApplicationName
			Буфер,						// [in, out, optional] LPWSTR                lpCommandLine
			null,						// [in, optional]      LPSECURITY_ATTRIBUTES lpProcessAttributes
			null,						// [in, optional]      LPSECURITY_ATTRIBUTES lpThreadAttributes
			FALSE,						// [in]                BOOL                  bInheritHandles
			NORMAL_PRIORITY_CLASS,		// [in]                DWORD                 dwCreationFlags
			null,						// [in, optional]      LPVOID                lpEnvironment
			null,						// [in, optional]      LPCWSTR               lpCurrentDirectory
			&Startup_Info_W,			// [in]                LPSTARTUPINFOW        lpStartupInfo
			&Process_Information		// [out]               LPPROCESS_INFORMATION lpProcessInformation
		);

		if (!Результат)
		{
			Исключение_Процесса Исключение_Процесса;

			Исключение_Процесса.Сообщение = L"Ошибка в CreateProcessW()";

			Исключение_Процесса.GetLastError = Фреймворк::GetLastError();

			Исключение_Процесса.Параметры_Uni_16_Le[0] = Путь;

			Исключение_Процесса.Параметры_Uni_16_Le[1] = Аргументы;

			Исключение_Процесса.Файл = __FILEW__;

			Исключение_Процесса.Номер_Строки = __LINE__;

			throw Исключение_Процесса;
		}
	}
}
