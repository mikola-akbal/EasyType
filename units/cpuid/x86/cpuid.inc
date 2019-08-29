; extern "C" bool cpuid_supported;
EXTERN _cpuid_supported: BYTE
; extern "C" bool cpuid_aes;
EXTERN _cpuid_aes: BYTE
; extern "C" bool cpuid_tsc;
EXTERN _cpuid_tsc: BYTE
; extern "C" bool cpuid_sse;
EXTERN _cpuid_sse: BYTE
; extern "C" bool cpuid_sse2;
EXTERN _cpuid_sse2: BYTE
; extern "C" bool cpuid_rdrand;
EXTERN _cpuid_rdrand: BYTE
; extern "C" bool cpuid_popcnt;
EXTERN _cpuid_popcnt: BYTE
; extern "C" bool cpuid_avx;
EXTERN _cpuid_avx: BYTE
; extern "C" bool cpuid_sha;
EXTERN _cpuid_sha: BYTE
; extern "C" bool cpuid_bmi1;
EXTERN _cpuid_bmi1: BYTE
; extern "C" bool cpuid_bmi2;
EXTERN _cpuid_bmi2: BYTE
; extern "C" bool cpuid_avx512f;
EXTERN _cpuid_avx512f: BYTE

; Presence of combinations of specified extensions

; extern "C" bool cpuid_sse2_aes;
EXTERN _cpuid_sse2_aes: BYTE
; extern "C" bool cpuid_sse2_sha;
EXTERN _cpuid_sse2_sha: BYTE
