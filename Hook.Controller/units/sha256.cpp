#include <string.h>

#include "generic.h"
#include "errors.h"
#include "sha256.h"
#include "Исключение.h"

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
	#include <bcrypt.h>
}

#pragma comment(lib, "Bcrypt.lib")




proc sha256_hash(byte * Сообщение, const uint32 Длина, byte * Хэш){

	Windows::BCRYPT_ALG_HANDLE Описатель_Криптографического_Алгоритма = null;

	Windows::NTSTATUS Результат = Windows::BCryptOpenAlgorithmProvider(
		&Описатель_Криптографического_Алгоритма, // [out] BCRYPT_ALG_HANDLE * phAlgorithm,
		L"SHA256",                               // [in] LPCWSTR pszAlgId,
		null,                                    // [in] LPCWSTR pszImplementation,
		0                                        // [in] ULONG dwFlags
	);

	if (Результат != 0) // #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
	{
		error_uint64(L"BCryptOpenAlgorithmProvider() - Результат != STATUS_SUCCESS. Результат = ", Результат);

		throw new Исключение(L"Результат != STATUS_SUCCESS");
	}




	Результат = Windows::BCryptHash(
		Описатель_Криптографического_Алгоритма, // BCRYPT_ALG_HANDLE hAlgorithm,
		null,                                   // PUCHAR pbSecret,
		0,                                      // ULONG cbSecret,
		Сообщение,                              // PUCHAR pbInput,
		Длина,                                  // ULONG cbInput,
		Хэш,                                    // PUCHAR pbOutput,
		32                                      // ULONG cbOutput
	);




	Windows::BCryptCloseAlgorithmProvider(
		Описатель_Криптографического_Алгоритма, // [in, out] BCRYPT_ALG_HANDLE hAlgorithm,
		0                                       // [in] ULONG dwFlags
	);




	if (Результат != 0) // #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
	{
		error_uint64(L"BCryptHash() - Результат != STATUS_SUCCESS. Результат = ", Результат);

		throw new Исключение(L"Результат != STATUS_SUCCESS");
	}
}
