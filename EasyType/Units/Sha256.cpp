namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Bcrypt_H

		#define Bcrypt_H

		#include <bcrypt.h>

		#pragma comment(lib, "Bcrypt.lib")

	#endif
}




#include "Generic.h"
#include "Sha256.h"
#include "Исключение.h"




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




namespace Sha256
{
	proc
	Вычислить_Хэш
	(
		readonly byte * readonly Сообщение,
		readonly uint32 Длина,
		byte * readonly Хэш
	)
	{
		Framework::BCRYPT_ALG_HANDLE
		Описатель_Криптографического_Алгоритма = null;




		#define Освободить_Описатель_Криптографического_Алгоритма()											\
			if (Описатель_Криптографического_Алгоритма != null)												\
			{																								\
				readonly																					\
				Framework::NTSTATUS																			\
				Результат =																					\
				Framework::BCryptCloseAlgorithmProvider														\
				(																							\
					Описатель_Криптографического_Алгоритма,													\
					0																						\
				);																							\
																											\
				if (Результат != STATUS_SUCCESS_)															\
				{																							\
					Исключение_Sha256 Исключение_Sha256;													\
																											\
					Исключение_Sha256.Сообщение = L"Ошибка в BCryptCloseAlgorithmProvider()";				\
																											\
					Исключение_Sha256.Код_Ошибки = Результат;												\
																											\
					Исключение_Sha256.Файл = __FILEW__;														\
																											\
					Исключение_Sha256.Номер_Строки = __LINE__;												\
																											\
					throw Исключение_Sha256;																\
				}																							\
			}																								\




		try
		{
			Framework::NTSTATUS
			Результат =
			Framework::BCryptOpenAlgorithmProvider
			(
				&Описатель_Криптографического_Алгоритма,	// [out] BCRYPT_ALG_HANDLE * phAlgorithm
				L"SHA256",									// [in]  LPCWSTR             pszAlgId
				null,										// [in]  LPCWSTR             pszImplementation
				0											// [in]  ULONG               dwFlags
			);

			if (Результат != STATUS_SUCCESS_)
			{
				Исключение_Sha256 Исключение_Sha256;

				Исключение_Sha256.Сообщение = L"Ошибка в BCryptOpenAlgorithmProvider()";

				Исключение_Sha256.Код_Ошибки = Результат;

				Исключение_Sha256.Файл = __FILEW__;

				Исключение_Sha256.Номер_Строки = __LINE__;

				throw Исключение_Sha256;
			}




			Результат =
			Framework::BCryptHash
			(
				Описатель_Криптографического_Алгоритма,		// BCRYPT_ALG_HANDLE hAlgorithm
				null,										// PUCHAR            pbSecret
				0,											// ULONG             cbSecret
				(byte *)Сообщение,							// PUCHAR            pbInput
				Длина,										// ULONG             cbInput
				Хэш,										// PUCHAR            pbOutput
				32											// ULONG             cbOutput
			);

			if (Результат != STATUS_SUCCESS_)
			{
				Исключение_Sha256 Исключение_Sha256;

				Исключение_Sha256.Сообщение = L"Ошибка в BCryptHash()";

				Исключение_Sha256.Код_Ошибки = Результат;

				Исключение_Sha256.Файл = __FILEW__;

				Исключение_Sha256.Номер_Строки = __LINE__;

				throw Исключение_Sha256;
			}




			Освободить_Описатель_Криптографического_Алгоритма();
		}
		catch (...)
		{
			Освободить_Описатель_Криптографического_Алгоритма();

			throw;
		}
	}
}
