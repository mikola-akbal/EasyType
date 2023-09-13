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




		proc
		Адрес_IPv4_В_Строку
		(
			readonly uint32 Адрес,
			ascii8 * readonly Буфер,
			readonly uint Длина_Буфера_В_Байтах
		)
		{
			if (Буфер == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Буфер == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Длина_Буфера_В_Байтах < 16)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Длина_Буфера_В_Байтах < 16";

				Исключение.Параметры_Uint64[0] = Длина_Буфера_В_Байтах;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::in_addr
			In_Addr;

			In_Addr.S_un.S_addr = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Адрес);




			// Return value:
			// 
			// A pointer to the NULL character inserted at the end of the string representation of the IPv4 address

			Фреймворк::RtlIpv4AddressToStringA
			(
				&In_Addr,		// [in]  const in_addr * Addr
				Буфер			// [out] PSTR            S
			);




			// На всякий случай, завершаем буфер нулём

			Буфер[Длина_Буфера_В_Байтах - 1] = 0;
		}




		proc
		Адрес_IPv4_В_Строку
		(
			readonly uint32 Адрес,
			uni_16_le * readonly Буфер,
			readonly uint Длина_Буфера_В_Символах
		)
		{
			if (Буфер == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Буфер == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Длина_Буфера_В_Символах < 16)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Длина_Буфера_В_Символах < 16";

				Исключение.Параметры_Uint64[0] = Длина_Буфера_В_Символах;

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			Фреймворк::in_addr
			In_Addr;

			In_Addr.S_un.S_addr = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Адрес);




			// Return value:
			// 
			// A pointer to the NULL character inserted at the end of the string representation of the IPv4 address

			Фреймворк::RtlIpv4AddressToStringW
			(
				&In_Addr,		// [in]  const in_addr * Addr
				Буфер			// [out] PWSTR           S
			);




			// На всякий случай, завершаем буфер нулём

			Буфер[Длина_Буфера_В_Символах - 1] = 0;
		}
	}
}
