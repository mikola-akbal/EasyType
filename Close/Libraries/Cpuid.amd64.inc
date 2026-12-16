; extern "C" bool Cpuid_Supported;
EXTERN Cpuid_Supported: BYTE

; extern "C" bool Cpuid_Aes;
EXTERN Cpuid_Aes: BYTE

; extern "C" bool Cpuid_Tsc;
EXTERN Cpuid_Tsc: BYTE

; extern "C" bool Cpuid_Sse;
EXTERN Cpuid_Sse: BYTE

; extern "C" bool Cpuid_Sse2;
EXTERN Cpuid_Sse2: BYTE

; extern "C" bool Cpuid_Rdrand;
EXTERN Cpuid_Rdrand: BYTE

; extern "C" bool Cpuid_Popcnt;
EXTERN Cpuid_Popcnt: BYTE

; extern "C" bool Cpuid_Avx;
EXTERN Cpuid_Avx: BYTE

; extern "C" bool Cpuid_Sha;
EXTERN Cpuid_Sha: BYTE

; extern "C" bool Cpuid_Bmi1;
EXTERN Cpuid_Bmi1: BYTE

; extern "C" bool Cpuid_Bmi2;
EXTERN Cpuid_Bmi2: BYTE

; extern "C" bool Cpuid_Avx512f;
EXTERN Cpuid_Avx512f: BYTE




; Presence of combinations of specified extensions

; extern "C" bool Cpuid_Sse2_Aes;
EXTERN Cpuid_Sse2_Aes: BYTE

; extern "C" bool Cpuid_Sse2_Sha;
EXTERN Cpuid_Sse2_Sha: BYTE
