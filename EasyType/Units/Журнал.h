#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Журнал
/// </summary>
namespace Журнал
{
	/// <summary>
	/// Исключение журнала
	/// </summary>
	class Исключение_Журнала : public Исключение
	{
		public: Исключение_Журнала() : Исключение()
		{
			Имя_Типа = L"Исключение_Журнала";
		}
	};




	extern "C" proc journal_record(readonly ascii8 * readonly Строка);




	proc Запись_Исключения(readonly::Исключение * readonly Исключение);




	proc Запись(readonly ascii8 * readonly Строка);

	proc Запись(readonly ascii8 * readonly Строка_0, readonly ascii8 * readonly Строка_1);

	proc Запись(readonly ascii8 * readonly Строка_0, readonly ascii8 * readonly Строка_1, readonly ascii8 * readonly Строка_2);

	proc Запись(readonly ascii8 * readonly Строка_0, readonly ascii8 * readonly Строка_1, readonly ascii8 * readonly Строка_2, readonly ascii8 * readonly Строка_3);




	proc Запись(readonly uni_16_le * readonly Строка);

	proc Запись(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1);

	proc Запись(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2);

	proc Запись(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2, readonly uni_16_le * readonly Строка_3);

	proc Запись(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2, readonly uni_16_le * readonly Строка_3, readonly uni_16_le * readonly Строка_4);

	proc Запись(readonly uni_16_le * readonly Строка_0, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2, readonly uni_16_le * readonly Строка_3, readonly uni_16_le * readonly Строка_4, readonly uni_16_le * readonly Строка_5);




	proc Запись(readonly uni_16_le * readonly Строка_Uni_16_Le, readonly ascii8 * readonly Строка_Ascii_8);




	proc Запись_Строка_Uint64(readonly ascii8 * readonly Строка, readonly uint64 Значение);

	proc Запись_Строка_Uint64(readonly uni_16_le * readonly Строка, readonly uint64 Значение);




	proc Запись_Строка_Uint64_Строка(readonly uni_16_le * readonly Строка_0, readonly uint64 Значение, readonly uni_16_le * readonly Строка_1);




	proc Запись_Строка_Uint64_Строка_Строка(readonly uni_16_le * readonly Строка_0, readonly uint64 Значение, readonly uni_16_le * readonly Строка_1, readonly uni_16_le * readonly Строка_2);

	proc Запись_Строка_Uint64_Строка_Строка(readonly ascii8 * readonly Строка_0, readonly uint64 Значение, readonly ascii8 * readonly Строка_1, readonly ascii8 * readonly Строка_2);




	proc Запись_Строка_Uint64_Строка_Uint64(readonly uni_16_le * readonly Строка_0, readonly uint64 Значение_0, readonly uni_16_le * readonly Строка_1, readonly uint64 Значение_1);




	proc Запись_Строка_Uint64_Строка_Указатель(readonly uni_16_le * readonly Строка_0, readonly uint64 Значение, readonly uni_16_le * readonly Строка_1, readonly generic * readonly Указатель);




	proc Запись_Строка_Шестнадцатеричное(readonly ascii8 * readonly Строка, readonly uint64 value);

	proc Запись_Строка_Real64(readonly ascii8 * readonly Строка, readonly real64 value);

	proc Запись_Строка_Память(readonly ascii8 * readonly Строка, readonly byte * readonly Память, readonly uint Длина);




	proc Запись_Errno(int Errno);

	proc Запись_Errno();




	proc Запись_GetLastError(readonly uint32 Последняя_Ошибка);

	proc Запись_GetLastError();




	proc Запись_Кода_И_Описания_Ошибки(readonly uint32 Код_Ошибки);

	proc Запись_Описания_Ошибки(readonly uint32 Код_Ошибки);

	proc Запись_Ошибки_Wsa();

	proc Запись_Ошибки_Общего_Диалога();
}
