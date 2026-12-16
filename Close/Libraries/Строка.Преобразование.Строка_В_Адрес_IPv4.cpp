namespace
Фреймворк
{
	#ifndef Winsock2_H

		#define Winsock2_H

		#include <winsock2.h>

		#pragma comment(lib, "Ws2_32.lib")

	#endif




	#ifndef Ws2tcpip_H

		#define Ws2tcpip_H

		#include <ws2tcpip.h>

	#endif




	#ifndef Ip2string_H

		#define Ip2string_H

		#include <ip2string.h>

		#pragma comment(lib, "ntdll.lib")
	#endif
}




#include "Строка.h"




namespace
Строка
{
	namespace
	Преобразование
	{
		/// <summary>
		/// То же, что STATUS_SUCCESS
		/// </summary>
		/// 
		/// <remarks>
		/// ntstatus.h:
		/// 
		/// #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
		/// </remarks>
		#define STATUS_SUCCESS_ (0)




		uint32
		Строка_В_Адрес_IPv4(readonly ascii7 * readonly Строка)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::PCSTR
			Указатель_На_Символ_Завершивший_Преобразование = null;

			Фреймворк::in_addr
			In_Addr;




			readonly
			Фреймворк::NTSTATUS
			Результат =
			Фреймворк::RtlIpv4StringToAddressA
			(
				Строка,													// [in]  PCSTR     S
				TRUE,													// [in]  BOOLEAN   Strict
				&Указатель_На_Символ_Завершивший_Преобразование,		// [out] PCSTR *   Terminator
				&In_Addr												// [out] in_addr * Addr
			);




			if (Результат != STATUS_SUCCESS_)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RtlIpv4StringToAddressA()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Ascii_7[0] = Строка;

				Исключение.Параметры_Указатели[0] = Строка;

				Исключение.Параметры_Указатели[1] = &Указатель_На_Символ_Завершивший_Преобразование;

				Исключение.Параметры_Указатели[2] = Указатель_На_Символ_Завершивший_Преобразование;

				Исключение.Параметры_Указатели[3] = &In_Addr;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Вызов RtlIpv4StringToAddressA() успешен




			return
			Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный((uint32)In_Addr.S_un.S_addr);
		}




		uint32
		Строка_В_Адрес_IPv4(readonly uni_16_le * readonly Строка)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::LPCWSTR
			Указатель_На_Символ_Завершивший_Преобразование = null;

			Фреймворк::in_addr
			In_Addr;




			readonly
			Фреймворк::NTSTATUS
			Результат =
			Фреймворк::RtlIpv4StringToAddressW
			(
				Строка,													// [in]  PCWSTR    S
				TRUE,													// [in]  BOOLEAN   Strict
				&Указатель_На_Символ_Завершивший_Преобразование,		// [out] LPCWSTR * Terminator
				&In_Addr												// [out] in_addr * Addr
			);




			if (Результат != STATUS_SUCCESS_)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Ошибка в RtlIpv4StringToAddressW()";

				Исключение.Код_Ошибки = Результат;

				Исключение.Параметры_Uni_16_Le[0] = Строка;

				Исключение.Параметры_Указатели[0] = Строка;

				Исключение.Параметры_Указатели[1] = &Указатель_На_Символ_Завершивший_Преобразование;

				Исключение.Параметры_Указатели[2] = Указатель_На_Символ_Завершивший_Преобразование;

				Исключение.Параметры_Указатели[3] = &In_Addr;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			// Вызов RtlIpv4StringToAddressW() успешен




			return
			Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный((uint32)In_Addr.S_un.S_addr);
		}
	}
}
