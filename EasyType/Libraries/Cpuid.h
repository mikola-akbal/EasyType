#pragma once




#include "Generic.h"




/// <summary>
/// Получает данные Cpuid
/// </summary>
proc
Получить_Cpuid();




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкцию "cpuid"
/// </summary>
/// 
/// <remarks>
/// "The ID flag (bit 21) in the EFLAGS register indicates support for the "cpuid" instruction.
/// If a software procedure can set and clear this flag, the processor executing the procedure
/// supports the "cpuid" instruction."
/// </remarks>
extern "C"
bool
Cpuid_Supported;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции AES-NI
/// </summary>
/// 
/// <remarks>
/// AES-NI - AES New Instruction Set.
/// Proposed by Intel in March 2008.
/// Starting from Westmere microarchitecture - January 2010.
/// 
/// cpuid(eax = 1) = > ecx[bit 25] - AES - NI.
/// </remarks>
extern "C"
bool
Cpuid_Aes;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкцию "rdtsc" - чтение Time-Stamp Counter
/// </summary>
/// 
/// <remarks>
/// cpuid(eax = 1) => edx[bit 4] - Time Stamp Counter
/// </remarks>
extern "C"
bool
Cpuid_Tsc;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции SSE
/// </summary>
/// 
/// <remarks>
/// cpuid(eax = 1) => edx[bit 25] - SSE
/// </remarks>
extern "C"
bool
Cpuid_Sse;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции SSE2
/// </summary>
/// 
/// <remarks>
/// cpuid(eax = 1) => edx[bit 26] - SSE2
/// </remarks>
extern "C"
bool
Cpuid_Sse2;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкцию "rdrand"
/// </summary>
/// 
/// <remarks>
/// RDRAND - Intel on-chip hardware random number generator.
/// Ivy Bridge - 2012.
/// 
/// cpuid(eax = 1) = > ecx[bit 30] - RDRAND.
/// </remarks>
extern "C"
bool
Cpuid_Rdrand;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкцию "popcnt"
/// </summary>
/// 
/// <remarks>
/// POPCNT - Population count (number of bits set to 1).
/// Starting from Nehalem microarchitecture - November 2008.
/// 
/// cpuid(eax = 1) = > ecx[bit 23] - POPCNT.
/// </remarks>
extern "C"
bool
Cpuid_Popcnt;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции AVX
/// </summary>
/// 
/// <remarks>
/// AVX - Advanced Vector Extensions.
/// Starting from Sandy Bridge microarchitecture - January 2011.
/// 
/// cpuid(eax = 1) = > ecx[bit 28] - AVX.
/// </remarks>
extern "C"
bool
Cpuid_Avx;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции SHA-NI
/// </summary>
/// 
/// <remarks>
/// Intel SHA extensions.
/// Introduced on Intel Goldmont microarchitecture.
/// Apollo Lake - April 2016.
/// Cannon Lake - May 2018.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 29] - SHA-NI.
/// </remarks>
extern "C"
bool
Cpuid_Sha;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции BMI1
/// </summary>
/// 
/// <remarks>
/// Intel Bit Manipulation Instructions.
/// Starting from Haswell microarchitecture - June 2013.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 3] - BMI1.
/// </remarks>
extern "C"
bool
Cpuid_Bmi1;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции BMI2
/// </summary>
/// 
/// <remarks>
/// Intel Bit Manipulation Instructions.
/// Starting from Haswell microarchitecture - June 2013.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 8] - BMI2.
/// </remarks>
extern "C"
bool
Cpuid_Bmi2;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции AVX512F
/// </summary>
/// 
/// <remarks>
/// AVX512F - AVX-512 Foundation.
/// Proposed by Intel in July 2013.
/// Skylake microarchitecture - August 2015.
/// Xeon Phi x200 - June 2016.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 16] - AVX512F.
/// </remarks>
extern "C"
bool
Cpuid_Avx512f;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции SSE2 и AES-NI
/// </summary>
extern "C"
bool
Cpuid_Sse2_Aes;




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкции SSE2 и SHA-NI
/// </summary>
extern "C"
bool
Cpuid_Sse2_Sha;
