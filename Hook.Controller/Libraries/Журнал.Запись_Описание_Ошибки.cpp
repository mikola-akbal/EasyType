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




#include "Журнал.h"




namespace
Журнал
{
	static
	proc
	Запись_Описание_Ошибки
	(
		readonly uint32 Код_Ошибки,
		readonly uint16 Id_Языка
	)
	{
		readonly
		uint
		Длина_Буфера_В_Символах =
		2000;




		uni_16_le
		Буфер[Длина_Буфера_В_Символах];




		readonly
		Фреймворк::DWORD
		Результат =
		Фреймворк::FormatMessageW
		(
			FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,		// [in]           DWORD     dwFlags
			null,															// [in, optional] LPCVOID   lpSource
			Код_Ошибки,														// [in]           DWORD     dwMessageId
			Id_Языка,														// [in]           DWORD     dwLanguageId
			(Фреймворк::LPWSTR)Буфер,										// [out]          LPWSTR    lpBuffer
			Длина_Буфера_В_Символах,										// [in]           DWORD     nSize
			null															// [in, optional] va_list * Arguments
		);

		if (Результат == 0)
		{
			Запись(L"Записать_Описание_Ошибки() - Ошибка в FormatMessageW() - получить описание ошибки не удалось. Код_Ошибки = ", Код_Ошибки, L". Id_Языка = ", Id_Языка, L". GetLastError() = ", Фреймворк::GetLastError());

			return;
		}




		// На всякий случай, ставим завершающий null в конце буфера

		Буфер[Длина_Буфера_В_Символах - 1] = 0;




		readonly
		uint
		Длина_Описания_В_Символах =
		::Строка::Uni_16_Le::Длина_В_Символах(Буфер);




		if (Длина_Описания_В_Символах > 2)
		{
			if (Буфер[Длина_Описания_В_Символах - 1] == '\n')
			{
				Буфер[Длина_Описания_В_Символах - 1] = 0;
			}

			if (Буфер[Длина_Описания_В_Символах - 2] == '\r')
			{
				Буфер[Длина_Описания_В_Символах - 2] = 0;
			}
		}




		Запись_Шестнадцатеричное(L"Описание ошибки (", Id_Языка, L") = ", Буфер);
	}




	proc
	Запись_Описание_Ошибки(readonly uint32 Код_Ошибки)
	{
		try
		{
			// MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US)

			readonly
			uint16
			Русский_Россия =
			(((uint16)(SUBLANG_RUSSIAN_RUSSIA)) << 10) | (uint16)(LANG_RUSSIAN);




			readonly
			uint16
			Английский_США =
			(((uint16)(SUBLANG_ENGLISH_US)) << 10) | (uint16)(LANG_ENGLISH);




			Запись_Описание_Ошибки
			(
				Код_Ошибки,			// readonly uint32 Код_Ошибки
				Русский_Россия		// readonly uint16 Id_Языка
			);




			Запись_Описание_Ошибки
			(
				Код_Ошибки,			// readonly uint32 Код_Ошибки
				Английский_США		// readonly uint16 Id_Языка
			);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}
}
